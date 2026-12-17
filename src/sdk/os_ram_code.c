/*
 * TK5 CFW — RAM-Resident OS / Virtual-Stack / Context-Switch Code
 *
 * Dissolves asm/reloc/50_data_code_tu00.S (12 gates, 0x02005640..0x02005846):
 *   - fn_02005640: monotonic 0.5 ms OS timestamp from JL_TIMER0 + g_ram_0a74
 *   - fn_020056a0: monotonic 1 ms OS timestamp (fn_02005640() >> 1)
 *   - fn_020056a8: current task name lookup against ro_01e381b0 task table
 *   - fn_020056de: TCB + 8 helper
 *   - fn_020056e2: virtual-stack swap / page resize (rom_vfree_v2/vmalloc_v2/vcopy_)
 *   - fn_0200576e: context-switch virtual-stack wrapper (g_ram_562c -> g_ram_33a4)
 *   - fn_02005784: TCB + 64 (stack base) accessor
 *   - fn_02005788: TCB + 4 accessor
 *   - fn_0200578c: PendSV context switch ISR (naked, usp/ssp swap)
 *   - fn_020057fa: OS hook no-op
 *   - fn_020057fc: OSStartHighRdy — launch first task (naked)
 *   - fn_0200582a: OS tick ISR wrapper -> rom_vTickISR (naked)
 *
 * Every function runs from RAM (.data_code). fn_02005640 is placed in
 * ".data_code.tu_0" so SORT_BY_NAME(.data_code.tu_*) in linker/ac632n_app.ld
 * anchors fn_02005640 at the exact start of .data_code (0x02005640), matching
 * the MPU region start computed by fn_01e1338a.
 */

#include <stddef.h>
#include <stdint.h>

#ifndef TK5_HOST_TEST

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#define DCODE       __attribute__((section(".data_code")))
#define DCODE_FIRST __attribute__((section(".data_code.tu_0")))

extern void fn_02005860(void);
extern void fn_02005864(void);
extern void fn_01e32d56(void);
extern void fn_01e32da8(uint32_t tcb);
extern void fn_01e33922(void);

extern const uint8_t ro_01e381b0[];
extern const char ro_01e378a8[];

#define JL_TIMER0_CNT_REG  ((volatile uint32_t *)0x001BE0F0u)
#define JL_TIMER0_PRD_REG  ((volatile uint32_t *)0x001BE0F4u)

/* sub_02005640 — monotonic 0.5 ms tick counter */
DCODE_FIRST uint32_t fn_02005640(void) {
    volatile uint32_t *tick_ptr = (volatile uint32_t *)(void *)g_ram_0a74;
    volatile uint32_t *last_ptr = (volatile uint32_t *)(void *)g_ram_33a0;

    uint32_t tick = *tick_ptr;
    uint32_t cnt = *JL_TIMER0_CNT_REG;
    uint32_t prd = *JL_TIMER0_PRD_REG;
    uint32_t frac = (cnt * 20u) / prd;

    uint32_t t_low = tick & 0x07ffffffu;
    uint32_t prev = *last_ptr;
    uint32_t cur = frac + t_low * 20u;
    uint32_t base = t_low * 20u;

    if (((int32_t)cur < (int32_t)prev) && (cur < prev)) {
        cur += 20u;
        if ((int32_t)cur < (int32_t)prev) {
            *tick_ptr = *tick_ptr + 1u;
            return prev;
        }
        base += 20u;
    }

    uint32_t res = base + frac;
    *last_ptr = res;
    return res;
}

/* sub_020056a0 — monotonic 1 ms counter */
DCODE uint32_t fn_020056a0(void) {
    return fn_02005640() >> 1;
}

/* sub_020056a8 — resolve current OS task name via ro_01e381b0 table */
DCODE const char *fn_020056a8(void) {
    fn_02005860();
    const char *cur = rom_os_current_task_rom();
    const uint8_t *ent = ro_01e381b0;
    const char *name = ro_01e378a8;

    for (;;) {
        if (rom_strcmp(name, cur) == 0) {
            fn_02005864();
            return *(const char *const *)(const void *)ent;
        }
        ent += 12;
        name = *(const char *const *)(const void *)ent;
        if (name == NULL) {
            fn_02005864();
            return cur;
        }
    }
}

/* sub_020056de — offset pointer by +8 */
DCODE uint32_t fn_020056de(uint32_t ptr) {
    return ptr + 8u;
}

/* sub_020056e2 — virtual-stack swap & page resize between TCBs */
DCODE void fn_020056e2(uint32_t old_tcb, uint32_t new_tcb) {
    if (new_tcb == old_tcb) {
        return;
    }

    volatile uint32_t *dbg = (volatile uint32_t *)(void *)g_ram_3ab0;
    dbg[10] = old_tcb;
    dbg[11] = new_tcb;

    volatile uint32_t *old_w = (volatile uint32_t *)(uintptr_t)old_tcb;
    volatile uint32_t *new_w = (volatile uint32_t *)(uintptr_t)new_tcb;

    uint32_t old_base = old_w[16] + 128u;
    uint32_t old_sp = old_w[0];
    if (old_sp < old_base) {
        fn_01e32d56();
        old_sp = old_w[0];
    }

    uint32_t new_base = new_w[16] + 128u;
    uint32_t new_sp = new_w[0];
    uint32_t old_sp_al = old_sp & 0xffffff80u;
    if (new_sp < new_base) {
        fn_01e32d56();
        new_sp = new_w[0];
    }

    uint32_t canary = *(volatile uint32_t *)(uintptr_t)old_base;
    uint32_t old_len = old_sp_al - old_base;
    uint32_t new_len = (new_sp & 0xffffff80u) - new_base;
    if (canary != 0x5a5a5a5au) {
        fn_01e32d56();
    }

    int32_t diff = (int32_t)(old_len - new_len);
    if (diff >= 1) {
        rom_vfree_v2((void *)(uintptr_t)(old_base + new_len), (size_t)(uint32_t)diff);
        rom_vcopy_((void *)(uintptr_t)new_base, (const void *)(uintptr_t)old_base,
                   (size_t)new_len);
    } else {
        if (diff <= -1) {
            rom_vmalloc_v2((void *)(uintptr_t)(new_base + old_len),
                           (size_t)(uint32_t)(-diff));
        }
        rom_vcopy_((void *)(uintptr_t)new_base, (const void *)(uintptr_t)old_base,
                   (size_t)old_len);
    }

    if (new_len >= 5u) {
        volatile uint8_t *dst = (volatile uint8_t *)(uintptr_t)new_base;
        dst[3] = 0x5au;
        dst[2] = 0x5au;
        dst[1] = 0x5au;
        dst[0] = 0x5au;
    }
}

/* sub_0200576e — swap virtual stack from g_ram_562c (current) to g_ram_33a4 (next) */
DCODE void fn_0200576e(void) {
    uint32_t **next_pp = *(uint32_t ***)(void *)g_ram_33a4;
    uint32_t **cur_pp = *(uint32_t ***)(void *)g_ram_562c;
    fn_020056e2((uint32_t)(uintptr_t)(*cur_pp), (uint32_t)(uintptr_t)(*next_pp));
}

/* sub_02005784 — read TCB + 64 */
DCODE uint32_t fn_02005784(uint32_t tcb) {
    return *(const uint32_t *)(uintptr_t)(tcb + 64u);
}

/* sub_02005788 — read TCB + 4 */
DCODE uint32_t fn_02005788(uint32_t tcb) {
    return *(const uint32_t *)(uintptr_t)(tcb + 4u);
}

/* sub_0200578c — PendSV context-switch ISR (exact usp/ssp register save/restore) */
DCODE __attribute__((naked)) void fn_0200578c(void) {
    __asm__ volatile(
        "cli\n"
        "[--sp] = {r1, r0}\n"
        "[--sp] = {psr}\n"
        "r0 = 1827328\n"
        "r1 = [r0 + 0]\n"
        "r1 &= 4294967287\n"
        "[r0 + 0] = r1\n"
        "{psr} = [sp++]\n"
        "{r1, r0} = [sp++]\n"
        "sp = usp\n"
        "[--sp] = {r15-r0}\n"
        "[--sp] = {psr, rets, reti}\n"
        "r1 = g_ram_562c\n"
        "r1 = [r1 + 0]\n"
        "r1 = [r1 + 0]\n"
        "r0 = sp\n"
        "[r1 + 0] = r0\n"
        "sp = ssp\n"
        "call fn_0200576e\n"
        "call rom_OS_ClrPending\n"
        "r0 = g_ram_33a4\n"
        "r0 = [r0 + 0]\n"
        "r0 = [r0 + 0]\n"
        "r0 = [r0 + 0]\n"
        "sp = r0\n"
        "{psr, rets, reti} = [sp++]\n"
        "{r15-r0} = [sp++]\n"
        "usp = sp\n"
        "sp = ssp\n"
        "[--sp] = {r0}\n"
        "[--sp] = {psr}\n"
        "r0 = 1827328\n"
        "[r0 + 0] |= 8\n"
        "{psr} = [sp++]\n"
        "{r0} = [sp++]\n"
        "sti\n"
        "rti\n"
        ::: "memory"
    );
}

/* sub_020057fa — OS no-op hook */
DCODE void fn_020057fa(void) {
}

/* sub_020057fc — OSStartHighRdy: launch initial RTOS task */
DCODE __attribute__((naked)) void fn_020057fc(void) {
    __asm__ volatile(
        "cli\n"
        "r0 = g_ram_562c\n"
        "r0 = [r0 + 0]\n"
        "r0 = [r0 + 0]\n"
        "call fn_01e32da8\n"
        "call fn_01e33922\n"
        "r0 = g_ram_562c\n"
        "r0 = [r0 + 0]\n"
        "r0 = [r0 + 0]\n"
        "r0 = [r0 + 0]\n"
        "sp = r0\n"
        "{psr, rets, reti} = [sp++]\n"
        "{r15-r0} = [sp++]\n"
        "sti\n"
        "rti\n"
        ::: "memory"
    );
}

/* sub_0200582a — OS tick ISR trampoline -> rom_vTickISR */
DCODE __attribute__((naked)) void fn_0200582a(void) {
    __asm__ volatile(
        "[--sp] = {psr}\n"
        "[--sp] = {r1, r0}\n"
        "r0 = g_ram_0a74\n"
        "r1 = [r0 + 0]\n"
        "r1 += 1\n"
        "[r0 + 0] = r1\n"
        "{r1, r0} = [sp++]\n"
        "{psr} = [sp++]\n"
        "goto rom_vTickISR\n"
        ::: "memory"
    );
}

#else /* TK5_HOST_TEST */
typedef int tk5_os_ram_code_host_stub_t;
#endif /* !TK5_HOST_TEST */

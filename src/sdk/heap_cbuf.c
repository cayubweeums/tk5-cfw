/* JieLi AC632N SDK OS heap, IRQ/tick core, task-stack VMM allocator, and cbuf ops.
 *
 * Dissolves 31 of 32 remaining gates in asm/reloc/10_text1_tu13.S (all except
 * deep-sleep engine fn_01e32e64, handled in src/sdk/lowpower.c):
 *   - VMM-backed dynamic heap & task_create lock (32988..32ca4)
 *   - ICTRL / IRQ vector setup, tick timer hooks, OS mask_init (32cce..32dd8)
 *   - Idle hook & tickless sleep callbacks (337f2..33898)
 *   - Task-stack VMM bitmap allocator (33924, 33a20)
 *   - Tick timer init & LP ops registration (33ab8, 33aea)
 *   - Circular buffer remaining ops (33b18..33c2c)
 *
 * Stock ABI and linker symbol parity preserved 1-to-1.
 */
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Hardware registers & ROM-high IRQ vector table */
#define TK5_HW_IRQ_VEC_BASE  0x0000FF00u
#define TK5_TICK_CON_ADDR    0x001BE0ECu
#define TK5_TICK_CNT_ADDR    0x001BE0F0u
#define TK5_TICK_PRD_ADDR    0x001BE0F4u
#define TK5_IPCON_BASE_ADDR  0x001BE100u

#define TK5_HEAP_ALLOC_TAG   0x69680000u
#define TK5_HEAP_SIZE_MASK   0x9697FFFFu
#define TK5_STACK_CANARY_U32 0x5A5A5A5Au
#define TK5_DCODE_VMA_BIAS   0x02000000u

/* RAM-resident .data_code helpers (50_data_code_tu00.S) */
extern uint32_t fn_02005784(void *tcb);
extern void fn_0200578c(void);
extern void fn_020057fc(void);
extern void fn_0200582a(void);
extern void fn_02005860(void);
extern void fn_02005864(void);
extern void fn_0200587e(void);

/* External XIP helpers & 64-bit arithmetic (no libgcc in link) */
extern void fn_01e00b8e(int ch);
extern void fn_01e00b90(const char *fmt, ...);
extern void fn_01e1302e(void);
extern void fn_01e1303c(void);
extern uint32_t fn_01e1351a(const void *ops);
extern uint64_t fn_01e2b926(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi);
extern uint64_t fn_01e2baae(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi);
extern void fn_01e32e64(uint32_t expected_idle_time);

/* Rodata anchors (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35ebc[];
extern const uint8_t ro_01e35f40[];
extern const uint8_t ro_01e377f6[];
extern const uint8_t ro_01e39128[];

/* Forward declarations for cross-function references in this TU */
void fn_01e32b36(void);
void *fn_01e32b3a(uint32_t size);
void fn_01e32b90(void *ptr);
void fn_01e32ca4(void);
void fn_01e32d0c(uint32_t idx, uint32_t prio, uint32_t handler);
void fn_01e337f2(void);
void *fn_01e33924(uint32_t size);
void fn_01e33a20(void *ptr);

typedef struct tk5_cbuffer {
    uint8_t *begin;      /* +0  */
    uint8_t *end;        /* +4  */
    uint8_t *read_ptr;   /* +8  */
    uint8_t *write_ptr;  /* +12 */
    uint8_t *tmp_ptr;    /* +16 */
    uint32_t tmp_len;    /* +20 */
    uint32_t data_len;   /* +24 */
    uint32_t total_len;  /* +28 */
    uint32_t reserved;   /* +32 */
} tk5_cbuffer_t;

static inline uint32_t tk5_dcode_sram_addr(void (*fn)(void))
{
    return (uint32_t)(uintptr_t)fn - TK5_DCODE_VMA_BIAS;
}

/* =========================================================================
 * Group A: VMM-Backed Dynamic Heap & IRQ-Locked os_task_create (32988..32ca4)
 * ========================================================================= */

/* sub_01e32988: heap fatal panic (disables IRQs and spins forever). */
void fn_01e32988(void)
{
    fn_02005860();
    for (;;) {
    }
}

/* sub_01e32b36: cold trap tail for fn_01e3298e (preserves global gate symbol). */
void fn_01e32b36(void)
{
    fn_01e32988();
    for (;;) {
    }
}

/* sub_01e32ca4: cold trap tail for fn_01e32b90 (preserves global gate symbol). */
void fn_01e32ca4(void)
{
    fn_01e32988();
    for (;;) {
    }
}

/* sub_01e3298e: pvPortMalloc over 128B VMM pages. */
void *fn_01e3298e(uint32_t size)
{
    if (size == 0u) {
        fn_01e32b36();
    }

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint32_t *ram_3ab0 = (uint32_t *)(void *)g_ram_3ab0;
    uint32_t *ram_3cb0 = (uint32_t *)(void *)g_ram_3cb0;
    uint32_t end_node = ram_3ab0[14]; /* +56 */

    if (end_node == 0u) {
        uint32_t vstart = rom_vmem_start();
        uint32_t base = (uint32_t)(uintptr_t)rom_vmalloc_((void *)(uintptr_t)vstart, 128u);
        uint32_t vend = rom_vmem_end();
        uint32_t top = (uint32_t)(uintptr_t)rom_vmalloc_((void *)(uintptr_t)(vend - 128u), 128u);

        ram_3cb0[3] = base; /* +12: head.next */
        ram_3cb0[2] = 0u;   /* +8:  head.size */

        uint32_t aligned_end = (((top + (127u - base) + 128u) & ~127u) + base - 8u) & ~3u;
        end_node = aligned_end;
        ram_3ab0[14] = end_node;
        *(uint32_t *)(uintptr_t)(end_node + 0u) = 0u;
        *(uint32_t *)(uintptr_t)(end_node + 4u) = 0u;

        uint32_t total = end_node - base;
        *(uint32_t *)(uintptr_t)(base + 0u) = total;
        *(uint32_t *)(uintptr_t)(base + 4u) = end_node;
        ram_3ab0[15] = total; /* +60: min_ever_free */
        ram_3ab0[16] = total; /* +64: free_bytes */
    }

    if ((size & TK5_HEAP_ALLOC_TAG) != 0u) {
        fn_02005864();
        return (void *)0;
    }

    /* Stock alignment adds +4 even when (size + 4) is already 4B-aligned. */
    uint32_t tmp = size + 4u;
    uint32_t req = tmp + (4u - (tmp & 3u));
    if ((req & 3u) != 0u || req >= 65536u) {
        fn_01e32b36();
    }

    if ((req - 1u) >= ram_3ab0[16]) {
        fn_02005864();
        return (void *)0;
    }

    uint32_t prev = (uint32_t)(uintptr_t)(g_ram_3cb0 + 8u);
    uint32_t cur = ram_3cb0[3];
    uint32_t blk_sz;
    for (;;) {
        blk_sz = *(uint32_t *)(uintptr_t)(cur + 0u);
        if (blk_sz >= req) {
            break;
        }
        uint32_t next = *(uint32_t *)(uintptr_t)(cur + 4u);
        if (next == 0u) {
            break;
        }
        prev = cur;
        cur = next;
    }

    if (cur == end_node) {
        fn_02005864();
        return (void *)0;
    }

    uint32_t blk_addr = *(uint32_t *)(uintptr_t)(prev + 4u);
    uint32_t end_addr = blk_addr + req;
    uint32_t rem_to_page = 128u - (end_addr & 127u);
    if (rem_to_page <= 7u) {
        req += rem_to_page;
        end_addr = blk_addr + req;
    }

    uint32_t map_start = (blk_addr + 128u) & ~127u;
    uint32_t map_end = end_addr;
    if ((end_addr & 127u) != 0u) {
        uint32_t blk_end_page = (blk_sz + cur) & ~127u;
        uint32_t end_page = end_addr & ~127u;
        uint32_t ceil_page = (end_addr + 127u) & ~127u;
        map_end = (end_page == blk_end_page) ? end_page : ceil_page;
    }

    int32_t map_len = (int32_t)(map_end - map_start);
    if (map_len >= 1) {
        if (((uint32_t)map_len & 127u) != 0u) {
            fn_0200587e();
        }
        if ((int32_t)map_start <= 0) {
            if (map_start == 0u) {
                map_start = rom_vmem_start();
            } else {
                fn_0200587e();
                goto unlink_block;
            }
        }
        if (rom_vmalloc_((void *)(uintptr_t)map_start, (uint32_t)map_len) == (void *)(uintptr_t)(int32_t)-1) {
            fn_0200587e();
        }
    }

unlink_block:
    *(uint32_t *)(uintptr_t)(prev + 4u) = *(uint32_t *)(uintptr_t)(cur + 4u);
    blk_sz = *(uint32_t *)(uintptr_t)(cur + 0u);
    if ((blk_sz - req) >= 8u) {
        uint32_t split = cur + req;
        if ((split & 3u) != 0u) {
            fn_01e32b36();
        }
        if ((split & 127u) == 0u) {
            uint32_t blk_end_page = (blk_sz + cur) & ~127u;
            if (split != blk_end_page) {
                void *vr;
                if ((int32_t)split >= 1) {
                    vr = rom_vmalloc_((void *)(uintptr_t)split, 128u);
                } else if (split == (uint32_t)-1) {
                    uint32_t ve = rom_vmem_end();
                    vr = (void *)((uintptr_t)rom_vmalloc_((void *)(uintptr_t)(ve - 128u), 128u) + 128u);
                } else {
                    fn_0200587e();
                    goto split_link;
                }
                if (vr == (void *)(uintptr_t)(int32_t)-1) {
                    fn_0200587e();
                }
            }
        }
split_link:
        *(uint32_t *)(uintptr_t)(split + 0u) = *(uint32_t *)(uintptr_t)(cur + 0u) - req;
        *(uint32_t *)(uintptr_t)(cur + 0u) = req;
        *(uint32_t *)(uintptr_t)(split + 4u) = *(uint32_t *)(uintptr_t)(prev + 4u);
        *(uint32_t *)(uintptr_t)(prev + 4u) = split;
        blk_sz = *(uint32_t *)(uintptr_t)(cur + 0u);
    }

    uint32_t new_free = ram_3ab0[16] - blk_sz;
    ram_3ab0[16] = new_free;
    if (new_free < ram_3ab0[15]) {
        ram_3ab0[15] = new_free;
    }

    *(uint32_t *)(uintptr_t)(cur + 0u) |= TK5_HEAP_ALLOC_TAG;
    fn_02005864();

    uint32_t ret = blk_addr + 4u;
    if ((ret & 3u) != 0u) {
        fn_01e32b36();
    }
    return (void *)(uintptr_t)ret;
}

/* tk5_algo_slot_alloc124 / fn_01e32b3a: malloc wrapper. */
void *fn_01e32b3a(uint32_t size)
{
    return fn_01e3298e(size);
}
extern void *tk5_algo_slot_alloc124(uint32_t size) __attribute__((alias("fn_01e32b3a")));

/* sub_01e32b44: zalloc wrapper. */
void *fn_01e32b44(uint32_t size)
{
    void *p = fn_01e3298e(size);
    if (p != (void *)0) {
        rom_memset(p, 0, size);
    }
    return p;
}

/* tk5_settime_rom_unlock_5864 / fn_01e32b60: IRQ-locked 6-arg rom_os_task_create. */
int fn_01e32b60(void (*task_func)(void *), void *arg, uint8_t prio,
                uint32_t stack_size, int qsize, const char *name)
{
    fn_02005860();
    int rc = rom_os_task_create(task_func, arg, prio, stack_size, qsize, name);
    fn_02005864();
    return rc;
}
extern int tk5_settime_rom_unlock_5864(void (*task_func)(void *), void *arg, uint8_t prio,
                                       uint32_t stack_size, int qsize, const char *name)
    __attribute__((alias("fn_01e32b60")));

/* tk5_meas_call_09e5c / fn_01e32b90: vPortFree with coalescing & 128B VMM unmap. */
void fn_01e32b90(void *ptr)
{
    if (ptr == (void *)0) {
        return;
    }

    uint32_t hdr_addr = (uint32_t)(uintptr_t)ptr - 4u;
    uint32_t hdr = *(uint32_t *)(uintptr_t)hdr_addr;
    if ((hdr & TK5_HEAP_ALLOC_TAG) != TK5_HEAP_ALLOC_TAG) {
        fn_01e32ca4();
    }
    *(uint32_t *)(uintptr_t)hdr_addr = hdr & TK5_HEAP_SIZE_MASK;

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint32_t blk_sz = *(uint32_t *)(uintptr_t)hdr_addr;
    uint32_t *ram_3ab0 = (uint32_t *)(void *)g_ram_3ab0;
    ram_3ab0[16] += blk_sz;

    uint32_t prev;
    uint32_t next = (uint32_t)(uintptr_t)g_ram_3cb8;
    do {
        prev = next;
        next = *(uint32_t *)(uintptr_t)(prev + 4u);
    } while (next < hdr_addr);

    uint32_t prev_sz = *(uint32_t *)(uintptr_t)(prev + 0u);
    uint32_t node;
    uint32_t node_sz;
    uint32_t vfree_start;
    if ((prev + prev_sz) == hdr_addr) {
        node_sz = prev_sz + blk_sz;
        *(uint32_t *)(uintptr_t)(prev + 0u) = node_sz;
        if ((hdr_addr & ~127u) != (prev & ~127u)) {
            vfree_start = hdr_addr & ~127u;
        } else {
            vfree_start = hdr_addr;
        }
        node = prev;
    } else {
        vfree_start = (hdr_addr + 128u) & ~127u;
        node = hdr_addr;
        node_sz = blk_sz;
    }

    uint32_t vfree_end = blk_sz + hdr_addr;
    uint32_t node_end = node + node_sz;
    if ((vfree_start & 127u) != 0u) {
        vfree_start = (vfree_start + 127u) & ~127u;
    }

    if (next != ram_3ab0[14] && node_end == next) {
        uint32_t next_sz = *(uint32_t *)(uintptr_t)(next + 0u);
        node_sz += next_sz;
        *(uint32_t *)(uintptr_t)(node + 0u) = node_sz;
        *(uint32_t *)(uintptr_t)(node + 4u) = *(uint32_t *)(uintptr_t)(next + 4u);
        if (((next + next_sz) ^ next) > 127u) {
            vfree_end = next + 128u;
        }
    } else {
        *(uint32_t *)(uintptr_t)(node + 4u) = next;
    }

    uint32_t end_aligned = vfree_end & ~127u;
    int32_t unmap_len = (int32_t)(end_aligned - vfree_start);
    if (unmap_len >= 1) {
        int32_t neg_len = -unmap_len;
        if (((uint32_t)neg_len & 127u) != 0u) {
            fn_0200587e();
        }
        if (vfree_start != (uint32_t)-1 && (vfree_start & 127u) != 0u) {
            fn_0200587e();
        }
        if (neg_len < 1) {
            rom_vfree_((void *)(uintptr_t)vfree_start, (uint32_t)unmap_len);
        } else {
            uint32_t addr = vfree_start;
            if ((int32_t)addr < 1) {
                if (addr == 0u) {
                    addr = rom_vmem_start();
                } else if (addr == (uint32_t)-1) {
                    addr = rom_vmem_end() - 128u;
                } else {
                    goto link_prev;
                }
            }
            (void)rom_vmalloc_((void *)(uintptr_t)addr, (uint32_t)neg_len);
        }
    }

link_prev:
    if (prev != node) {
        *(uint32_t *)(uintptr_t)(prev + 4u) = node;
    }
    fn_02005864();
}
extern void tk5_meas_call_09e5c(void *ptr) __attribute__((alias("fn_01e32b90")));

/* =========================================================================
 * Group B: ICTRL, IRQ Vectors, Tick Timer Hooks & Early OS Init (32cce..32dd8)
 * ========================================================================= */

/* sub_01e32cce: disable enable-bit (bit 0) across all 64 ICTRL priority nibbles. */
void fn_01e32cce(void)
{
    for (uint32_t i = 0u; i < 64u; i++) {
        uint32_t shift = (i << 2) & 28u;
        uint32_t mask = 1u << shift;
        volatile uint32_t *ipcon = (volatile uint32_t *)(uintptr_t)(TK5_IPCON_BASE_ADDR + ((i >> 3) << 2));
        fn_02005860();
        *ipcon &= ~mask;
        fn_02005864();
    }
}

/* sub_01e32d08: pmalloc unused page count wrapper. */
uint32_t fn_01e32d08(void)
{
    return rom_pmalloc_get_unused_pages();
}

/* sub_01e32d0c: install IRQ vector handler and enable ICTRL priority nibble. */
void fn_01e32d0c(uint32_t idx, uint32_t prio, uint32_t handler)
{
    volatile uint32_t *vec = (volatile uint32_t *)(uintptr_t)TK5_HW_IRQ_VEC_BASE;
    vec[idx] = handler;

    uint32_t shift = (idx << 2) & 28u;
    uint32_t reg_idx = (idx >> 3) & 31u;
    volatile uint32_t *ipcon = (volatile uint32_t *)(uintptr_t)(TK5_IPCON_BASE_ADDR + (reg_idx << 2));
    uint32_t mask = 0xFu << shift;

    fn_02005860();
    uint32_t v = *ipcon & ~mask;
    if (prio >= 2u) {
        prio = 2u;
    }
    uint32_t nib = ((prio << 1) & 0xEu) | 1u;
    *ipcon = v | (nib << shift);
    fn_02005864();
}

/* sub_01e32d56: stack canary trap tail (tail-calls fn_0200587e). */
void fn_01e32d56(void)
{
    fn_0200587e();
}

/* sub_01e32d5e: register core tick ISR (IRQ 3) and PendSV context-switch ISR (IRQ 63). */
uint32_t fn_01e32d5e(void)
{
    fn_01e32d0c(3u, 1u, tk5_dcode_sram_addr(fn_0200582a));
    fn_01e32d0c(63u, 0u, tk5_dcode_sram_addr(fn_0200578c));
    return 0u;
}

/* sub_01e32d7c: stop core tick timer. */
void fn_01e32d7c(void)
{
    *(volatile uint32_t *)(uintptr_t)TK5_TICK_CON_ADDR = 0u;
}

/* sub_01e32d88: start core tick timer at clk / 100. */
void fn_01e32d88(void)
{
    volatile uint32_t *tick = (volatile uint32_t *)(uintptr_t)TK5_TICK_CON_ADDR;
    tick[1] = 0u;
    int32_t clk = *(const int32_t *)(const void *)g_ram_560c;
    tick[2] = (uint32_t)(clk / 100);
    tick[0] = 1u;
}

/* sub_01e32da8: map initial task stack pages, stamp canary, return IDLE handle. */
void *fn_01e32da8(void *tcb)
{
    uint32_t sp_top = *(const uint32_t *)tcb;
    uint32_t base = fn_02005784(tcb);
    uint32_t map_base = base + 128u;
    uint32_t map_end = sp_top & ~127u;
    (void)rom_vmalloc_((void *)(uintptr_t)map_base, map_end - map_base);

    volatile uint8_t *canary = (volatile uint8_t *)(uintptr_t)map_base;
    canary[3] = 0x5Au;
    canary[2] = 0x5Au;
    canary[1] = 0x5Au;
    canary[0] = 0x5Au;

    return rom_xTaskGetHandle((const char *)ro_01e377f6);
}

/* sub_01e32dd8: register mask-ROM OS hooks, stamp boot-stack canaries, bind IRQ 63. */
void fn_01e32dd8(void)
{
    rom_mask_init(
        fn_01e32b90,
        (void *(*)(size_t))(uintptr_t)fn_01e32b3a,
        fn_01e33a20,
        (void *(*)(size_t))(uintptr_t)fn_01e33924,
        fn_01e32e64,
        (void (*)(void))(uintptr_t)tk5_dcode_sram_addr(fn_020057fc),
        (void (*)(void))0,
        fn_01e337f2,
        fn_01e00b8e,
        fn_01e00b90
    );

    uint32_t *bot = (uint32_t *)(void *)g_ram_17a0;
    bot[3] = TK5_STACK_CANARY_U32;
    bot[2] = TK5_STACK_CANARY_U32;
    bot[1] = TK5_STACK_CANARY_U32;
    bot[0] = TK5_STACK_CANARY_U32;

    uint32_t *top = (uint32_t *)(void *)g_ram_1fb0;
    top[3] = TK5_STACK_CANARY_U32;
    top[2] = TK5_STACK_CANARY_U32;
    top[1] = TK5_STACK_CANARY_U32;
    top[0] = TK5_STACK_CANARY_U32;

    rom_os_get_curr_tcb_var((void **)(void *)g_ram_562c, (void **)(void *)g_ram_33a4);
    fn_01e32d0c(63u, 0u, tk5_dcode_sram_addr(fn_0200578c));
}

/* =========================================================================
 * Group C (excl. fn_01e32e64): Idle Hook & Tickless Sleep Callbacks (337f2..33898)
 * ========================================================================= */

/* sub_01e337f2: FreeRTOS idle_hook. */
void fn_01e337f2(void)
{
    fn_01e1302e();
    __asm__ volatile("idle" ::: "memory");
}

/* sub_01e3387c: inert epilogue stub for fn_01e337fc (no external callers). */
uint32_t fn_01e3387c(void)
{
    return 0u;
}

/* sub_01e337fc: tickless LP query_timeout callback. */
uint32_t fn_01e337fc(void)
{
    const uint8_t *p = ro_01e35ebc;
    const uint8_t *end = ro_01e35f40;
    if (p < end) {
        uint32_t all_idle = 1u;
        while (p < end) {
            uint32_t (*is_idle)(void) = *(uint32_t (**)(void))(const void *)(p + 8u);
            if (is_idle != (uint32_t (*)(void))0) {
                (void)is_idle();
                is_idle = *(uint32_t (**)(void))(const void *)(p + 8u);
                all_idle &= is_idle();
            }
            p += 12u;
        }
        if ((all_idle & 0xFFu) == 0u) {
            return 0u;
        }
    }

    int status = rom_eTaskConfirmSleepModeStatus();
    uint32_t idle_ticks = rom_prvGetExpectedIdleTime();
    uint32_t target_us;
    if (status == 0) {
        target_us = 0u;
    } else if (status == 2) {
        fn_01e1303c();
        target_us = (uint32_t)-2;
    } else {
        target_us = idle_ticks * 10000u;
    }

    uint32_t cnt = *(volatile uint32_t *)(uintptr_t)TK5_TICK_CNT_ADDR;
    uint32_t *ram_3ab0 = (uint32_t *)(void *)g_ram_3ab0;
    ram_3ab0[13] = cnt; /* +52 */

    uint64_t prod = fn_01e2b926(cnt, 0u, 1000000u, 0u);
    uint32_t clk = *(const uint32_t *)(const void *)g_ram_560c;
    uint32_t elapsed_us = (uint32_t)fn_01e2baae((uint32_t)prod, (uint32_t)(prod >> 32), clk, 0u);
    ram_3ab0[12] = elapsed_us; /* +48 */
    return target_us - elapsed_us;
}

/* sub_01e33880: tickless LP enter callback. */
void fn_01e33880(void *priv, uint32_t timeout_us)
{
    (void)priv;
    (void)timeout_us;
    g_ram_38b0[35] = 1u;
    *(volatile uint32_t *)(uintptr_t)TK5_TICK_CON_ADDR = 64u;
}

/* sub_01e33898: tickless LP exit callback (reads sleep_us in r1). */
void fn_01e33898(void *priv, uint32_t sleep_us)
{
    (void)priv;
    uint32_t *ram_3ab0 = (uint32_t *)(void *)g_ram_3ab0;
    const uint32_t *clk_slot = (const uint32_t *)(const void *)g_ram_560c;
    uint32_t rem_cnt;
    uint32_t clk;

    if (sleep_us == (uint32_t)-2) {
        rem_cnt = ram_3ab0[12]; /* +48 */
        clk = *clk_slot;
    } else {
        uint32_t ticks = sleep_us / 10000u;
        rom_vTaskStepTick(ticks);
        *(uint32_t *)(void *)g_ram_0a74 += ticks;

        uint32_t rem_us = sleep_us % 10000u;
        clk = *clk_slot;
        uint32_t clk_hi = (uint32_t)((int32_t)clk >> 31);
        uint64_t prod = fn_01e2b926(clk, clk_hi, rem_us, 0u);
        rem_cnt = (uint32_t)fn_01e2baae((uint32_t)prod, (uint32_t)(prod >> 32), 1000000u, 0u);
        ram_3ab0[12] = rem_cnt;
    }

    uint32_t new_cnt = rem_cnt + ram_3ab0[13]; /* +52 */
    int32_t prd = (int32_t)clk / 100;
    uint32_t prd_m1 = (uint32_t)(prd - 1);
    if (new_cnt >= prd_m1) {
        new_cnt = (uint32_t)(prd - 2);
    }

    volatile uint32_t *tick = (volatile uint32_t *)(uintptr_t)TK5_TICK_CON_ADDR;
    tick[1] = new_cnt;
    tick[2] = prd_m1;
    tick[0] = 65u;
    g_ram_38b0[35] = 0u;
}

/* =========================================================================
 * Group D: Task-Stack VMM Bitmap Allocator (33924, 33a20)
 * ========================================================================= */

/* sub_01e33924: allocate task stack from 128B VMM page bitmap (15-slot table). */
void *fn_01e33924(uint32_t size)
{
    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint32_t pages = size >> 7;
    uint32_t need = pages & 0xFFFFu;
    uint8_t *base_obj = g_ram_46f0;
    uint32_t *bitmap = (uint32_t *)(void *)(base_obj + 200u);
    uint32_t end_pg = *(const uint16_t *)(const void *)(base_obj + 274u);
    uint32_t cur_pg = *(const uint16_t *)(const void *)(base_obj + 272u);
    uint32_t run = 0u;

    for (;;) {
        uint32_t pg16 = cur_pg & 0xFFFFu;
        if (pg16 >= end_pg) {
            fn_0200587e();
            cur_pg = 0u;
            break;
        }
        uint32_t word = bitmap[(cur_pg & 0xFFE0u) >> 5];
        if ((word & (1u << (cur_pg & 31u))) != 0u) {
            run++;
        } else {
            run = 0u;
        }
        cur_pg++;
        if ((run & 0xFFFFu) >= need) {
            break;
        }
    }

    uint32_t run_end = cur_pg & 0xFFFFu;
    uint32_t start_raw = run_end - pages;
    uint32_t pg = start_raw & 0xFFFFu;
    while (pg < run_end) {
        uint32_t widx = (pg >> 5) & 0x7FFu;
        uint32_t bit = 1u << (pg & 31u);
        if ((bitmap[widx] & bit) == 0u) {
            fn_0200587e();
        }
        bitmap[widx] &= ~bit;
        pg++;
    }

    uint32_t *slots = (uint32_t *)(void *)(base_obj + 280u);
    uint32_t vbase = *(const uint32_t *)(const void *)(base_obj + 260u);
    uint32_t offset = (start_raw << 7) & 0x007FFF80u;
    uint32_t addr = vbase + offset;

    uint32_t idx;
    for (idx = 0u; idx < 15u; idx++) {
        if (slots[idx * 2u] == 0u) {
            slots[idx * 2u] = addr;
            slots[idx * 2u + 1u] = size;
            base_obj[400] = (uint8_t)(base_obj[400] + 1u);
            break;
        }
    }
    if (idx == 15u) {
        fn_0200587e();
        vbase = *(const uint32_t *)(const void *)(base_obj + 260u);
        addr = vbase + offset;
    }

    (void)rom_vmalloc_((void *)(uintptr_t)(addr + size - 128u), 128u);
    fn_02005864();
    return (void *)(uintptr_t)addr;
}

/* sub_01e33a20: free task stack back to VMM page bitmap and unmap pages. */
void fn_01e33a20(void *ptr)
{
    uint32_t addr = (uint32_t)(uintptr_t)ptr;
    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint8_t *base_obj = g_ram_46f0;
    uint32_t *slots = (uint32_t *)(void *)(base_obj + 280u);
    uint32_t pages = 0u;

    for (uint32_t idx = 0u; idx < 15u; idx++) {
        if (slots[idx * 2u] == addr) {
            pages = slots[idx * 2u + 1u] >> 7;
            slots[idx * 2u] = 0u;
            slots[idx * 2u + 1u] = 0u;
            base_obj[400] = (uint8_t)(base_obj[400] - 1u);
        }
    }

    uint32_t vbase = *(const uint32_t *)(const void *)(base_obj + 260u);
    uint32_t start_pg = ((addr - vbase) >> 7) & 0x1FFu;
    uint32_t count = pages & 0xFFFFu;
    uint32_t end_pg = start_pg + count;
    uint32_t *bitmap = (uint32_t *)(void *)(base_obj + 200u);

    for (uint32_t pg = start_pg; (pg & 0xFFFFu) < end_pg; pg++) {
        uint32_t widx = (pg & 0xFFE0u) >> 5;
        uint32_t bit = 1u << (pg & 31u);
        if ((bitmap[widx] & bit) != 0u) {
            fn_0200587e();
        }
        bitmap[widx] |= bit;
    }

    rom_vfree_(ptr, count << 7);
    fn_02005864();
}

/* =========================================================================
 * Group E: Tick Timer Init & LP Ops Registration (33ab8, 33aea)
 * ========================================================================= */

/* sub_01e33ab8: bind IRQ 3 tick ISR and start core tick timer. */
void fn_01e33ab8(void)
{
    fn_01e32d0c(3u, 1u, tk5_dcode_sram_addr(fn_0200582a));
    volatile uint32_t *tick = (volatile uint32_t *)(uintptr_t)TK5_TICK_CON_ADDR;
    tick[1] = 0u;
    int32_t clk = *(const int32_t *)(const void *)g_ram_560c;
    tick[2] = (uint32_t)(clk / 100 - 1);
    tick[0] = 65u;
}

/* sub_01e33aea: register OS tickless LP ops table (ro_01e39128). */
void fn_01e33aea(void)
{
    *(uint32_t *)(void *)g_ram_33a8 = fn_01e1351a(ro_01e39128);
}

/* =========================================================================
 * Group F: Circular Buffer (cbuf) Remaining Ops (33b18..33c2c)
 * ========================================================================= */

/* sub_01e33b18: cbuf_write. */
uint32_t fn_01e33b18(void *cbuf, const void *buf, uint32_t len)
{
    tk5_cbuffer_t *cb = (tk5_cbuffer_t *)cbuf;
    if (cb == (tk5_cbuffer_t *)0) {
        return 0u;
    }

    fn_02005860();
    if ((cb->total_len - cb->data_len) < len) {
        fn_02005864();
        return 0u;
    }

    uint32_t tail = (uint32_t)(uintptr_t)(cb->end - cb->write_ptr);
    uint8_t *new_wp;
    if (tail < len) {
        rom_memcpy(cb->write_ptr, buf, tail);
        uint32_t rem = len - tail;
        rom_memcpy(cb->begin, (const uint8_t *)buf + tail, rem);
        new_wp = cb->begin + rem;
    } else {
        rom_memcpy(cb->write_ptr, buf, len);
        new_wp = cb->write_ptr + len;
    }

    cb->write_ptr = new_wp;
    uint32_t new_len = cb->data_len + len;
    cb->data_len = new_len;
    cb->tmp_len = new_len;
    cb->tmp_ptr = new_wp;
    fn_02005864();
    return len;
}

/* sub_01e33b80: cbuf_clear. */
void fn_01e33b80(void *cbuf)
{
    tk5_cbuffer_t *cb = (tk5_cbuffer_t *)cbuf;
    fn_02005860();
    uint8_t *begin = cb->begin;
    cb->read_ptr = begin;
    cb->write_ptr = begin;
    cb->tmp_ptr = begin;
    cb->data_len = 0u;
    cb->tmp_len = 0u;
    fn_02005864();
}

/* sub_01e33bb2: cbuf_read_peek (does not advance read_ptr). */
uint32_t fn_01e33bb2(void *cbuf, void *buf, uint32_t len)
{
    tk5_cbuffer_t *cb = (tk5_cbuffer_t *)cbuf;
    if (cb == (tk5_cbuffer_t *)0) {
        return 0u;
    }

    fn_02005860();
    uint8_t *end = cb->end;
    uint8_t *rp = cb->read_ptr;
    if (rp >= end) {
        rp = cb->begin;
        cb->read_ptr = rp;
    }

    if (cb->data_len < len) {
        fn_02005864();
        return 0u;
    }

    uint32_t tail = (uint32_t)(uintptr_t)(end - rp);
    uint32_t first = (tail > len) ? len : tail;
    rom_memcpy(buf, rp, first);
    uint32_t rem = len - first;
    if (rem != 0u) {
        rom_memcpy((uint8_t *)buf + first, cb->begin, rem);
    }

    fn_02005864();
    return len;
}

/* sub_01e33c00: cbuf_read_updata (advance read_ptr after peek). */
void fn_01e33c00(void *cbuf, uint32_t len)
{
    tk5_cbuffer_t *cb = (tk5_cbuffer_t *)cbuf;
    fn_02005860();
    uint8_t *rp = cb->read_ptr + len;
    cb->read_ptr = rp;
    if (rp >= cb->end) {
        rp = cb->begin + (uintptr_t)(rp - cb->end);
        cb->read_ptr = rp;
    }
    uint32_t new_len = cb->data_len - len;
    cb->data_len = new_len;
    cb->tmp_len = new_len;
    fn_02005864();
}

/* sub_01e33c2c: cbuf_read (zeroes buf on short read; memcpy runs unlocked). */
uint32_t fn_01e33c2c(void *cbuf, void *buf, uint32_t len)
{
    tk5_cbuffer_t *cb = (tk5_cbuffer_t *)cbuf;
    if (cb == (tk5_cbuffer_t *)0) {
        return 0u;
    }

    uint8_t *end = cb->end;
    uint8_t *rp = cb->read_ptr;
    uint32_t dl = cb->data_len;
    if (rp >= end) {
        rp = cb->begin;
        cb->read_ptr = rp;
    }

    if (dl < len) {
        rom_memset(buf, 0, len);
        return 0u;
    }

    uint32_t tail = (uint32_t)(uintptr_t)(end - rp);
    uint32_t first = (tail > len) ? len : tail;
    rom_memcpy(buf, rp, first);
    uint32_t rem = len - first;
    uint8_t *new_rp;
    if (rem != 0u) {
        rom_memcpy((uint8_t *)buf + first, cb->begin, rem);
        new_rp = cb->begin + rem;
    } else {
        new_rp = rp + first;
    }

    fn_02005860();
    cb->data_len -= len;
    cb->tmp_len -= len;
    cb->read_ptr = new_rp;
    fn_02005864();
    return len;
}

#endif /* TK5_HOST_TEST */

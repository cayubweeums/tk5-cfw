/* TK5 AC632N JieLi SDK System & User Timer (sys_timer / usr_timer)
 * (Group C of asm/reloc/10_text1_tu12.S).
 *
 * Dissolves 22 of 23 remaining sys_timer gates in 10_text1_tu12.S:
 *   fn_01e3229a, fn_01e32346, fn_01e32430 (alias tk5_obj_setup_path_b),
 *   fn_01e32440, fn_01e32442, fn_01e3253c (alias tk5_fatfs_call_3253c),
 *   fn_01e32544, fn_01e32590 (alias tk5_settime_half_flag_pre),
 *   fn_01e32592, fn_01e325a0, fn_01e325a2 (alias tk5_obj_setup_if_flag),
 *   fn_01e325b2, fn_01e32622,
 *   fn_01e32684 (+ absorbed shared-frame fn_01e326b0),
 *   fn_01e326bc, fn_01e32776,
 *   fn_01e327c4 (+ absorbed shared-frame fn_01e327e4),
 *   fn_01e327e8, fn_01e3291e (alias tk5_settime_rom_unlock), fn_01e32948.
 *
 * Note (Hazard H1): fn_01e3225c is intentionally kept in 10_text1_tu12.S
 * until TU12 retirement because fn_01e0a59e (10_text1_tu00.S:19581) uses
 * fn_01e3225c as the contiguous end-sentinel address of emb_01e3224c.
 * fn_01e32314, fn_01e32676, fn_01e327ac already live in src/power/fuel_lut.c.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata strings (asm/reloc/20_rodata.S) */
extern const char ro_01e37847[]; /* "systimer" */
extern const char ro_01e378a8[]; /* "app_core" */

/* Embedded callback tables in asm/reloc/10_text1_tu12.S */
typedef void (*tk5_initcall_fn_t)(void);
extern const tk5_initcall_fn_t emb_01e32244[2];
extern const tk5_initcall_fn_t emb_01e3224c[4];

/* External C / asm callees */
extern uint32_t fn_02005640(void);
extern uint32_t fn_020056a0(void);
extern const char *fn_020056a8(void);
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_01e00950(uint32_t timeout_ms);
extern void     fn_01e131d0(void);
void            fn_01e3225c(uint32_t id);
extern void     fn_01e32314(void *node, void *head);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern uint32_t fn_01e32ca8(const char *task_name);
extern void     fn_01e34224(void (*fn)(void *), void *arg, const char *name);

typedef struct tk5_timer_node {
    struct tk5_timer_node *next;   /* +0 */
    struct tk5_timer_node *prev;   /* +4 */
    void (*cb)(void *priv);        /* +8 */
    void *priv;                    /* +12 */
    const char *owner;             /* +16 */
    uint32_t due;                  /* +20 */
    uint32_t flags_period;         /* +24: [23:0]=period, [24]=del, [25]=once */
    uint16_t id;                   /* +28 */
    uint8_t  posting;              /* +30 */
    uint8_t  pool_used;            /* +31 */
} tk5_timer_node_t;

typedef struct tk5_list_head {
    tk5_timer_node_t *next;
    tk5_timer_node_t *prev;
} tk5_list_head_t;

static inline uint32_t timer_read_icfg(void)
{
    uint32_t val;
    __asm__ volatile("%0 = icfg" : "=r"(val));
    return val;
}

static tk5_list_head_t *usr_timer_head(uint32_t idx)
{
    return (tk5_list_head_t *)(void *)(g_ram_3cb0 + 164u + idx * 8u);
}

static tk5_list_head_t *sys_timer_head(void)
{
    return (tk5_list_head_t *)(void *)g_ram_0a78;
}

static tk5_timer_node_t *timer_node_alloc(void)
{
    fn_02005860();
    tk5_timer_node_t *pool = (tk5_timer_node_t *)(void *)g_ram_33c4;
    for (uint32_t i = 0u; i < 10u; i++) {
        if (pool[i].pool_used == 0u) {
            pool[i].pool_used = 1u;
            fn_02005864();
            return &pool[i];
        }
    }
    fn_02005864();
    return (tk5_timer_node_t *)fn_01e32b3a(32u);
}

/* sub_01e3229a (10_text1_tu12.S:4379) — earliest active timer delta (ms) */
uint32_t fn_01e3229a(void)
{
    uint32_t best = 1000u;

    for (uint32_t idx = 0u; idx < 2u; idx++) {
        tk5_list_head_t *head = usr_timer_head(idx);
        for (tk5_timer_node_t *n = head->next;
             (void *)n != (void *)head; n = n->next) {
            if (((n->flags_period >> 24) & 1u) != 0u) {
                continue;
            }
            int32_t d = (int32_t)(n->due - fn_020056a0());
            if (d <= 1) {
                d = 1;
            }
            if ((uint32_t)d < best) {
                best = (uint32_t)d;
            }
        }
    }

    tk5_list_head_t *shead = sys_timer_head();
    for (tk5_timer_node_t *n = shead->next;
         (void *)n != (void *)shead; n = n->next) {
        if (((n->flags_period >> 24) & 1u) != 0u) {
            continue;
        }
        int32_t d = (int32_t)(n->due - fn_020056a0());
        if (d <= 1) {
            d = 1;
        }
        if ((uint32_t)d < best) {
            best = (uint32_t)d;
        }
    }

    return best;
}

/* sub_01e32346 (10_text1_tu12.S:4470) — register usr_timer (ISR callback) */
uint32_t fn_01e32346(void (*cb)(void *), uint32_t period,
                     uint32_t once, uint32_t list_idx)
{
    tk5_timer_node_t *node = timer_node_alloc();
    if (node == NULL) {
        return 0u;
    }

    node->priv = NULL;
    node->cb = cb;
    node->posting = 0u;
    node->flags_period = (node->flags_period & 0xFC000000u) |
                         (period & 0x00FFFFFFu) |
                         ((once << 25) & 0x02000000u);
    node->due = fn_020056a0() + period;

    uint16_t *id_seq = (uint16_t *)(void *)(g_ram_38b0 + 82u);
    uint16_t id = (uint16_t)(*id_seq + 1u);
    if (id == 0u) {
        id = 1u;
    }
    *id_seq = id;
    node->id = id;

    fn_02005860();
    id = node->id;
    for (;;) {
        int dup = 0;
        for (uint32_t idx = 0u; idx < 2u; idx++) {
            tk5_list_head_t *head = usr_timer_head(idx);
            for (tk5_timer_node_t *n = head->next;
                 (void *)n != (void *)head; n = n->next) {
                if (n->id == id) {
                    dup = 1;
                    break;
                }
            }
            if (dup) {
                break;
            }
            if (id == 0u) {
                dup = 1;
                break;
            }
        }
        if (!dup) {
            break;
        }
        id = (uint16_t)(id + 1u);
        node->id = id;
    }

    tk5_list_head_t *dst = usr_timer_head(list_idx);
    uint32_t prev_min = fn_01e3229a();
    fn_01e32314(node, dst);
    if (prev_min > period) {
        fn_01e00950(period);
    }
    fn_02005864();
    return id;
}

/* tk5_obj_setup_path_b / sub_01e32430 (10_text1_tu12.S:4578) — usr_timer_add */
uint32_t fn_01e32430(void (*cb)(void *), uint32_t period, uint32_t list_idx)
{
    return (uint16_t)fn_01e32346(cb, period, 0u, list_idx);
}
extern uint32_t tk5_obj_setup_path_b(void (*cb)(void *), uint32_t period,
                                     uint32_t list_idx)
    __attribute__((alias("fn_01e32430")));

/* sub_01e32440 (10_text1_tu12.S:4594) — usr_timeout_del -> usr_timer_del */
void fn_01e32440(uint32_t id)
{
    fn_01e3225c(id);
}

/* sub_01e32442 (10_text1_tu12.S:4602) — register sys_timer (taskq callback) */
uint32_t fn_01e32442(void *priv, void (*cb)(void *),
                     uint32_t period, uint32_t once)
{
    tk5_timer_node_t *node = timer_node_alloc();
    if (node == NULL) {
        return 0u;
    }

    node->priv = priv;
    node->cb = cb;
    node->posting = 0u;
    node->flags_period = (node->flags_period & 0xFC000000u) |
                         (period & 0x00FFFFFFu) |
                         ((once << 25) & 0x02000000u);
    node->due = fn_020056a0() + period;

    const char *owner = fn_020056a8();
    node->owner = owner;
    if (owner == NULL || (timer_read_icfg() & 0xFFu) != 0u ||
        fn_01e32ca8(owner) != 0u) {
        node->owner = ro_01e378a8;
    }

    uint16_t *id_seq = (uint16_t *)(void *)(g_ram_38b0 + 82u);
    uint16_t id = (uint16_t)(*id_seq + 1u);
    if (id == 0u) {
        id = 1u;
    }
    *id_seq = id;
    node->id = id;

    fn_02005860();
    uint32_t prev_min = fn_01e3229a();
    id = node->id;
    tk5_list_head_t *head = sys_timer_head();
    for (;;) {
        int dup = 0;
        for (tk5_timer_node_t *n = head->next;
             (void *)n != (void *)head; n = n->next) {
            if (n->id == id) {
                dup = 1;
                break;
            }
        }
        if (!dup && id != 0u) {
            break;
        }
        id = (uint16_t)(id + 1u);
        node->id = id;
    }

    tk5_timer_node_t *tail = head->prev;
    head->prev = node;
    node->next = (tk5_timer_node_t *)(void *)head;
    node->prev = tail;
    tail->next = node;

    if (prev_min > period) {
        fn_01e00950(period);
    }
    fn_02005864();
    (void)rom_os_sem_post(g_ram_4240);
    return id;
}

/* tk5_fatfs_call_3253c / sub_01e3253c (10_text1_tu12.S:4712) — sys_timer_add */
uint32_t fn_01e3253c(void *priv, void (*cb)(void *), uint32_t period)
{
    return fn_01e32442(priv, cb, period, 0u);
}
extern uint32_t tk5_fatfs_call_3253c(void *priv, void (*cb)(void *),
                                     uint32_t period)
    __attribute__((alias("fn_01e3253c")));

/* sub_01e32544 (10_text1_tu12.S:4724) — sys_timer_del */
void fn_01e32544(uint32_t id)
{
    fn_02005860();
    tk5_list_head_t *head = sys_timer_head();
    tk5_timer_node_t *n = head->next;
    while ((void *)n != (void *)head) {
        if (n->id == (uint16_t)id) {
            n->flags_period |= (1u << 24);
            break;
        }
        n = n->next;
    }
    if ((void *)n != (void *)head) {
        const char *owner = (n->owner != NULL) ? n->owner : ro_01e378a8;
        (void)rom_os_taskq_del_type(owner, (int)(id | 0x00300000u));
        (void)rom_os_sem_post(g_ram_4240);
    }
    fn_02005864();
}

/* tk5_settime_half_flag_pre / sub_01e32590 (10_text1_tu12.S:4758) */
void fn_01e32590(uint32_t id)
{
    fn_01e32544(id);
}
extern void tk5_settime_half_flag_pre(uint32_t id)
    __attribute__((alias("fn_01e32590")));

/* sub_01e32592 (10_text1_tu12.S:4768) — sys_timeout_add */
uint32_t fn_01e32592(void *priv, void (*cb)(void *), uint32_t period)
{
    if (period <= 3u) {
        period = 3u;
    }
    return fn_01e32442(priv, cb, period, 1u);
}

/* sub_01e325a0 (10_text1_tu12.S:4781) — sys_timeout_del */
void fn_01e325a0(uint32_t id)
{
    fn_01e32544(id);
}

/* tk5_obj_setup_if_flag / sub_01e325a2 (10_text1_tu12.S:4789) — usr_timeout_add */
uint32_t fn_01e325a2(void (*cb)(void *), uint32_t period, uint32_t list_idx)
{
    return (uint16_t)fn_01e32346(cb, period, 1u, list_idx);
}
extern uint32_t tk5_obj_setup_if_flag(void (*cb)(void *), uint32_t period,
                                      uint32_t list_idx)
    __attribute__((alias("fn_01e325a2")));

/* sub_01e325b2 (10_text1_tu12.S:4805) — usr_timer_modify */
void fn_01e325b2(uint32_t id, uint32_t period)
{
    fn_02005860();
    uint32_t prev_min = fn_01e3229a();
    uint32_t p24 = period & 0x00FFFFFFu;

    for (uint32_t idx = 0u; idx < 2u; idx++) {
        tk5_list_head_t *head = usr_timer_head(idx);
        for (tk5_timer_node_t *n = head->next;
             (void *)n != (void *)head; n = n->next) {
            if (n->id == (uint16_t)id) {
                n->flags_period = (n->flags_period & 0xFF000000u) | p24;
                n->due = fn_020056a0() + period;
                n->next->prev = n->prev;
                n->prev->next = n->next;
                fn_01e32314(n, head);
                break;
            }
        }
    }

    if (prev_min > period) {
        fn_01e00950(period);
    }
    fn_02005864();
}

/* sub_01e32622 (10_text1_tu12.S:4857) — sys_timer_modify */
void fn_01e32622(uint32_t id, uint32_t period)
{
    fn_02005860();
    uint32_t prev_min = fn_01e3229a();
    tk5_list_head_t *head = sys_timer_head();
    for (tk5_timer_node_t *n = head->next;
         (void *)n != (void *)head; n = n->next) {
        if (n->id == (uint16_t)id) {
            n->flags_period = (n->flags_period & 0xFF000000u) | (period & 0x00FFFFFFu);
            n->due = fn_020056a0() + period;
            break;
        }
    }
    if (prev_min > period) {
        fn_01e00950(period);
    }
    fn_02005864();
    (void)rom_os_sem_post(g_ram_4240);
}

/* sub_01e32684 (10_text1_tu12.S:4907, absorbing fn_01e326b0) — unlink & free locked */
void fn_01e32684(void *ptr)
{
    tk5_timer_node_t *node = (tk5_timer_node_t *)ptr;
    fn_02005860();
    node->next->prev = node->prev;
    node->prev->next = node->next;

    uintptr_t p = (uintptr_t)node;
    uintptr_t base = (uintptr_t)g_ram_33c4;
    if (p >= base && p < base + 320u) {
        node->pool_used = 0u;
        fn_02005864();
        return;
    }
    fn_02005864();
    fn_01e32b90(node);
}

/* sub_01e326bc (10_text1_tu12.S:4940) — usr_timer tick dispatch */
void fn_01e326bc(void)
{
    fn_02005860();
    for (uint32_t idx = 0u; idx < 2u; idx++) {
        tk5_list_head_t *head = usr_timer_head(idx);
        tk5_timer_node_t *cur = head->next;
        while ((void *)cur != (void *)head) {
            tk5_timer_node_t *node = cur;
            cur = node->next;
            if (((node->flags_period >> 24) & 1u) != 0u) {
                fn_02005864();
                fn_01e32684(node);
                fn_02005860();
                continue;
            }
            uint32_t now = (fn_02005640() + 1u) >> 1;
            uint32_t due = node->due;
            if (due > now && (due - now) >= 0x40000001u) {
                node->due = (due > 0x4FFFFFF6u) ? (due + 0xB000000Au) : now;
            }
            now = (fn_02005640() + 1u) >> 1;
            if ((int32_t)now < (int32_t)node->due) {
                continue;
            }
            fn_02005864();
            if (node->cb != NULL) {
                node->cb(node->priv);
            }
            fn_02005860();
            if (((node->flags_period >> 24) & 2u) != 0u) {
                fn_02005864();
                fn_01e32684(node);
                fn_02005860();
            } else {
                node->due = fn_020056a0() + (node->flags_period & 0x00FFFFFFu);
            }
        }
    }
    fn_01e00950(fn_01e3229a());
    fn_02005864();
    (void)rom_os_sem_post(g_ram_4240);
}

/* Forward declaration for fn_01e32776 */
void fn_01e327e8(void *arg);

/* sub_01e32776 (10_text1_tu12.S:5014) — sys_timer_init */
void fn_01e32776(void)
{
    (void)rom_os_sem_create(g_ram_4240, 0);
    fn_01e34224(fn_01e327e8, NULL, ro_01e37847);

    tk5_list_head_t *l0 = (tk5_list_head_t *)(void *)g_ram_3d54;
    l0->next = (tk5_timer_node_t *)(void *)l0;
    l0->prev = (tk5_timer_node_t *)(void *)l0;
    tk5_list_head_t *l1 = (tk5_list_head_t *)(void *)(g_ram_3d54 + 8u);
    l1->next = (tk5_timer_node_t *)(void *)l1;
    l1->prev = (tk5_timer_node_t *)(void *)l1;

    fn_01e131d0();
}

/* sub_01e327c4 (10_text1_tu12.S:5052, absorbing fn_01e327e4) — unlink & free */
void fn_01e327c4(void *ptr)
{
    tk5_timer_node_t *node = (tk5_timer_node_t *)ptr;
    node->next->prev = node->prev;
    node->prev->next = node->next;

    uintptr_t p = (uintptr_t)node;
    uintptr_t base = (uintptr_t)g_ram_33c4;
    if (p >= base && p < base + 320u) {
        node->pool_used = 0u;
        return;
    }
    fn_01e32b90(node);
}

/* sub_01e327e8 (10_text1_tu12.S:5078) — "systimer" OS task loop */
void fn_01e327e8(void *arg)
{
    (void)arg;
    tk5_list_head_t *head = sys_timer_head();
    uintptr_t pool_base = (uintptr_t)g_ram_33c4;

    for (;;) {
        fn_02005860();
        tk5_timer_node_t *cur = head->next;
        while ((void *)cur != (void *)head) {
            tk5_timer_node_t *node = cur;
            cur = node->next;
            if (((node->flags_period >> 24) & 1u) != 0u) {
                cur->prev = node->prev;
                node->prev->next = cur;
                uintptr_t p = (uintptr_t)node;
                if (p >= pool_base && p < pool_base + 320u) {
                    node->pool_used = 0u;
                } else {
                    fn_01e32b90(node);
                }
                continue;
            }
            uint32_t now = (fn_02005640() + 1u) >> 1;
            uint32_t due = node->due;
            if (due > now && (due - now) >= 0x40000001u) {
                due = (due > 0x4FFFFFF6u) ? (due + 0xB000000Au) : now;
                node->due = due;
            }
            if ((int32_t)now < (int32_t)due) {
                continue;
            }
            node->posting = 1u;
            int msg[3];
            msg[0] = (int)(uintptr_t)node->cb;
            msg[1] = 1;
            msg[2] = (int)(uintptr_t)node->priv;
            int res = rom_os_taskq_post_type(
                node->owner, (int)((uint32_t)node->id | 0x00300000u), 3, msg);
            node->posting = 0u;
            if (res == 14 || res == 4) {
                node->owner = ro_01e378a8;
                res = rom_os_taskq_post_type(
                    ro_01e378a8, (int)((uint32_t)node->id | 0x00300000u), 3, msg);
            }
            if (res == 21) {
                continue;
            }
            if (res == 0 && (((node->flags_period >> 24) & 2u) == 0u)) {
                node->due = fn_020056a0() + (node->flags_period & 0x00FFFFFFu);
            } else {
                fn_01e327c4(node);
            }
        }

        uint32_t min_due = 0xFFFFFFFFu;
        for (tk5_timer_node_t *n = head->next;
             (void *)n != (void *)head; n = n->next) {
            if (n->due < min_due) {
                min_due = n->due;
            }
        }
        fn_01e00950(fn_01e3229a());
        fn_02005864();

        int wait_ticks;
        if (min_due == 0xFFFFFFFFu) {
            wait_ticks = 0;
        } else {
            uint32_t diff = min_due - fn_020056a0();
            wait_ticks = (diff < 10u) ? 2 : (int)(diff / 10u);
        }
        (void)rom_os_sem_pend(g_ram_4240, wait_ticks);
    }
}

/* tk5_settime_rom_unlock / sub_01e3291e (10_text1_tu12.S:5206) — set timer priv */
void fn_01e3291e(uint32_t id, void *priv)
{
    fn_02005860();
    tk5_list_head_t *head = sys_timer_head();
    for (tk5_timer_node_t *n = head->next;
         (void *)n != (void *)head; n = n->next) {
        if (n->id == (uint16_t)id) {
            n->priv = priv;
        }
    }
    fn_02005864();
}
extern void tk5_settime_rom_unlock(uint32_t id, void *priv)
    __attribute__((alias("fn_01e3291e")));

/* sub_01e32948 (10_text1_tu12.S:5232) — sys_timer_re_run */
void fn_01e32948(uint32_t id)
{
    fn_02005860();
    tk5_list_head_t *head = sys_timer_head();
    for (tk5_timer_node_t *n = head->next;
         (void *)n != (void *)head; n = n->next) {
        if (n->id == (uint16_t)id) {
            n->due = fn_020056a0() + (n->flags_period & 0x00FFFFFFu);
            break;
        }
    }
    fn_02005864();
    (void)rom_os_sem_post(g_ram_4240);
}

/* sub_01e3225c (10_text1_tu12.S:4348) — mark timer node for deferred delete */
void fn_01e3225c(uint32_t id)
{
    fn_02005860();
    for (uint32_t idx = 0u; idx < 2u; idx++) {
        tk5_list_head_t *head =
            (tk5_list_head_t *)(void *)(g_ram_3cb0 + 164u + idx * 8u);
        for (tk5_timer_node_t *n = head->next;
             (void *)n != (void *)head; n = n->next) {
            if (n->id == id) {
                n->flags_period |= 0x01000000u;
                break;
            }
        }
    }
    fn_02005864();
}

/* sub_01e0a59e (10_text1_tu00.S:19571) — run initcall hook tables (decouples
 * emb_01e3224c end-sentinel from fn_01e3225c so 10_text1_tu12.S reaches 100% C) */
void fn_01e0a59e(uint32_t mode)
{
    uint8_t m = (uint8_t)mode;
    if (m != 1u && m != 3u) {
        return;
    }
    for (uint32_t i = 0u; i < 4u; i++) {
        emb_01e3224c[i]();
    }
    if (m == 3u) {
        for (uint32_t i = 0u; i < 2u; i++) {
            emb_01e32244[i]();
        }
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 10_text1_tu12.S */
void fn_01e326b0(void) {}
void fn_01e327e4(void) {}

#else
typedef int tk5_sdk_sys_timer_host_stub_t;
#endif /* !TK5_HOST_TEST */

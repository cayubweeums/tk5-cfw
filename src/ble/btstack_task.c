/* TK5 JieLi BTstack Task, Device Table, CRC-16 & Channel Helpers
 * (Slice 2 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves 21 gates (350 insns):
 *   fn_01e2c5fe,
 *   fn_01e2c62a (+ absorbed fn_01e2c672),
 *   fn_01e2c676 (+ absorbed fn_01e2c680),
 *   fn_01e2c684, fn_01e2c6be,
 *   fn_01e2c726 (orphaned tail of replaced fn_01e2c6f6),
 *   fn_01e2c72a (+ absorbed fn_01e2c734),
 *   fn_01e2c76e, fn_01e2c7a8, fn_01e2c7da, fn_01e2c83c,
 *   fn_01e2f53e, fn_01e2f554,
 *   fn_01e2f572 (+ absorbed fn_01e2f5e4),
 *   fn_01e2f5f6, fn_01e2f642.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Embedded rodata tables in asm/reloc/10_text1_tu11.S & rodata */
extern const uint8_t  emb_01e2bec8[];
extern const uint8_t  emb_01e2bee4[];
extern const uint8_t  emb_01e2bf44[];
extern const uint16_t emb_01e2bfa4[];
extern const char     ro_01e37895[];

/* External C / asm callees */
extern const char *fn_020056a8(void);
extern void        fn_0200587e(void);
extern void        fn_01e2c308(uint32_t flag);
extern void        fn_01e2e008(void *arg);
extern void       *fn_01e32b3a(uint32_t size);
extern void        fn_01e32b90(void *ptr);
extern void        fn_01e33cc6(const void *evt);
extern int         fn_01e34224(void (*entry)(void *), void *arg, const char *name);
extern void        fn_01e3426a(const char *name);
extern void        fn_01e3ca28(void);
extern uint32_t    fn_01e3ca48(void);
extern void        fn_01e3ca9c(void);
extern void        fn_01e426dc(void *ch, uint32_t param);

static inline uint32_t btstack_read_icfg(void)
{
    uint32_t val;
    __asm__ volatile("%0 = icfg" : "=r"(val));
    return val;
}

/* sub_01e2c5fe (10_text1_tu11.S:1163) — find active device slot by 6-byte addr */
uint8_t *fn_01e2c5fe(const void *addr)
{
    uint8_t *base = g_ram_22a8;
    for (uint8_t *p = base; p < base + 24u; p += 24u) {
        if (rom_memcmp(addr, p, 6u) == 0 &&
            (*(const uint32_t *)(const void *)(p + 12u) & 0x20000000u) != 0u) {
            return p;
        }
    }
    return NULL;
}

/* sub_01e2c62a (10_text1_tu11.S:1190, absorbing fn_01e2c672) — active device */
uint8_t *fn_01e2c62a(void)
{
    uint8_t *base = g_ram_22a8;
    uint8_t *found = NULL;
    uint32_t count = 0u;

    for (uint8_t *p = base; p < base + 24u; p += 24u) {
        if ((*(const uint32_t *)(const void *)(p + 12u) & 0x20000000u) == 0u) {
            continue;
        }
        if (*(const uint16_t *)(const void *)(p + 6u) == 0u) {
            continue;
        }
        if ((*(const uint16_t *)(const void *)(p + 8u) & 0x2080u) == 0u) {
            found = p;
            count++;
        }
    }
    if (count == 0u) {
        return NULL;
    }
    if (count == 1u) {
        return found;
    }
    return fn_01e2c5fe(base + 64u);
}

/* sub_01e2c676 (10_text1_tu11.S:1237, absorbing fn_01e2c680) — device state */
uint32_t fn_01e2c676(void)
{
    uint8_t *p = fn_01e2c62a();
    return (p != NULL) ? (uint32_t)p[11] : 43u;
}

/* sub_01e2c684 (10_text1_tu11.S:1258) — nibble-table CRC-16 */
uint32_t fn_01e2c684(const uint8_t *buf, uint32_t len, uint32_t crc)
{
    if (len == 0u) {
        return crc & 0xFFFFu;
    }
    do {
        uint32_t b = *buf++;
        crc = (crc << 4) ^ emb_01e2bfa4[((crc >> 12) & 0xFu) ^ (b >> 4)];
        crc = (crc << 4) ^ emb_01e2bfa4[((crc >> 12) & 0xFu) ^ (b & 0xFu)];
        len--;
    } while ((len & 0xFFFFu) != 0u);
    return crc & 0xFFFFu;
}

/* sub_01e2c6be (10_text1_tu11.S:1288) — build 6-byte derived BD address */
void fn_01e2c6be(uint8_t *dst)
{
    const uint8_t *src = g_ram_0c3c;
    rom_memcpy(dst + 3u, src + 3u, 3u);
    uint32_t c = fn_01e2c684(src, 6u, 0u);
    uint32_t tmp = c;
    dst[1] = (uint8_t)(c >> 8);
    dst[0] = (uint8_t)c;
    dst[2] = (uint8_t)(fn_01e2c684((const uint8_t *)&tmp, 2u, c) + src[2]);
}

/* sub_01e2c72a (10_text1_tu11.S:1360, absorbing fn_01e2c734) — active flags */
uint32_t fn_01e2c72a(void)
{
    uint8_t *p = fn_01e2c62a();
    return (p != NULL) ? (uint32_t)*(const uint16_t *)(const void *)(p + 8u) : 0u;
}

/* sub_01e2c76e (10_text1_tu11.S:1421) — start btstack task */
int fn_01e2c76e(void)
{
    g_ram_10c0[0] = 1u;
    g_ram_10c4[0] = 1u;
    fn_01e3ca28();
    while (fn_01e3ca48() == 0u) {
        rom_os_time_dly(2u);
    }
    return fn_01e34224(fn_01e2e008, NULL, ro_01e37895);
}

/* sub_01e2c7a8 (10_text1_tu11.S:1447) — post sys_event for BT status */
void fn_01e2c7a8(const void *addr, uint32_t event_id, uint32_t code,
                 uint32_t val)
{
    uint32_t buf_w[6];
    uint8_t *buf = (uint8_t *)(void *)buf_w;
    *(uint16_t *)(void *)buf = 16u;
    if (addr != NULL) {
        rom_memcpy(buf + 9u, addr, 6u);
    }
    buf_w[1] = event_id;
    buf[8] = (uint8_t)code;
    buf_w[4] = val;
    fn_01e33cc6(buf);
}

/* sub_01e2c7da (10_text1_tu11.S:1476) — update device state & emit BT event */
void fn_01e2c7da(const void *addr, uint32_t status, uint32_t substate)
{
    uint32_t val = 170u;
    if (addr != NULL) {
        uint8_t *e = fn_01e2c5fe(addr);
        if (e != NULL) {
            if (status == 14u || status == 11u ||
                *(const uint16_t *)(const void *)(e + 6u) != 0u) {
                rom_memcpy(g_ram_2220 + 200u, addr, 6u);
            }
            uint8_t b16 = e[16];
            if (substate != 0u) {
                if ((*(const uint32_t *)(const void *)(e + 12u) & 15u) != 5u) {
                    substate = 46u;
                }
                e[11] = (uint8_t)substate;
            }
            val = (uint32_t)((b16 >> 6) & 1u);
        }
    }
    if (status != 0u) {
        g_ram_2220[272] = (uint8_t)status;
        fn_01e2c7a8(addr, 1129270784u, status, val);
    }
}

/* sub_01e2c83c (10_text1_tu11.S:1524) — shut down btstack task */
void fn_01e2c83c(void)
{
    if (g_ram_10c4[0] == 0u) {
        return;
    }
    void *sem = fn_01e32b3a(80u);
    if (sem == NULL) {
        fn_0200587e();
    }
    fn_01e2c308(0u);
    fn_01e3ca9c();

    uint32_t tries = 0u;
    while ((uintptr_t)emb_01e2bee4 < (uintptr_t)emb_01e2bf44) {
        uint8_t busy = 0u;
        for (const uint8_t *p = emb_01e2bee4;
             (uintptr_t)p < (uintptr_t)emb_01e2bf44; p += 12u) {
            typedef uint32_t (*busy_fn_t)(void);
            busy_fn_t fn = (busy_fn_t)(*(const uintptr_t *)(const void *)(p + 8u));
            busy = (uint8_t)(busy + fn());
        }
        if (busy == 0u) {
            break;
        }
        rom_os_time_dly(20u);
        tries++;
        if ((tries & 0xFFu) >= 16u) {
            break;
        }
    }

    fn_01e2c7da(NULL, 4u, 0u);
    (void)rom_os_sem_create(sem, 0);
    int msg = (int)(uintptr_t)sem;
    (void)rom_os_taskq_post_type(ro_01e37895, 4194308, 1, &msg);
    (void)rom_os_sem_pend((void *)(uintptr_t)msg, 0);
    fn_01e32b90((void *)(uintptr_t)msg);
    fn_01e3426a(ro_01e37895);
    g_ram_10c4[0] = 0u;
}

/* sub_01e2f53e (10_text1_tu11.S:6991) — close AVDTP/media codec ops */
void fn_01e2f53e(uint8_t *ch)
{
    uint8_t *ops = *(uint8_t **)(void *)(ch + 116u);
    if (ops != NULL) {
        typedef void (*close_fn_t)(void *);
        close_fn_t cb = (close_fn_t)(*(const uintptr_t *)(const void *)(ops + 20u));
        if (cb != NULL) {
            cb(ch);
        }
        *(void **)(void *)(ch + 116u) = NULL;
    }
}

/* sub_01e2f554 (10_text1_tu11.S:7010) — channel state change hook */
uint32_t fn_01e2f554(uint8_t *ch, uint32_t mode)
{
    if (mode != 0u) {
        fn_01e2f53e(ch);
        if (mode == 2u) {
            fn_01e426dc(ch, *(const uint16_t *)(const void *)(ch + 104u));
        }
    }
    return 0u;
}

/* sub_01e2f572 (10_text1_tu11.S:7037, absorbing fn_01e2f5e4) — media RX */
void fn_01e2f572(uint8_t *ch, uint8_t *pkt, uint32_t len)
{
    if (len < 12u) {
        return;
    }
    uint32_t extra = (*(const uint16_t *)(const void *)(ch + 106u) != 0u) ? 1u : 0u;
    uint32_t hdr = (((((uint32_t)pkt[0] | ((uint32_t)pkt[1] << 8)) << 2) & 60u) +
                    12u) | 1u;
    uint32_t off = hdr + extra;
    if (len < off) {
        return;
    }

    uint8_t *ops = *(uint8_t **)(void *)(ch + 116u);
    if (ops == NULL) {
        const uint8_t *begin = emb_01e2bec8;
        const uint8_t *end = emb_01e2bec8;
        uint32_t codec_type = ch[125];
        for (const uint8_t *p = begin; p < end; p += 24u) {
            if (*(const uint32_t *)(const void *)p == codec_type) {
                typedef uint32_t (*probe_fn_t)(uint32_t);
                typedef void (*open_fn_t)(void *);
                probe_fn_t probe = (probe_fn_t)(*(const uintptr_t *)(const void *)(p + 4u));
                if (probe(0u) == 0u) {
                    (void)probe(1u);
                    *(const uint8_t **)(void *)(ch + 116u) = p;
                    open_fn_t open_cb = (open_fn_t)(*(const uintptr_t *)(const void *)(p + 8u));
                    open_cb(ch);
                    ops = *(uint8_t **)(void *)(ch + 116u);
                    goto dispatch_rx;
                }
                break;
            }
        }
        *(void **)(void *)(ch + 116u) = NULL;
        return;
    }

dispatch_rx:
    {
        typedef void (*rx_fn_t)(uint8_t *, uint32_t);
        rx_fn_t rx_cb = (rx_fn_t)(*(const uintptr_t *)(const void *)(ops + 12u));
        rx_cb(pkt + off, (len - off) & 0xFFFFu);
    }
}

/* sub_01e2f5f6 (10_text1_tu11.S:7109) — alias wrapper to fn_01e2f53e */
void fn_01e2f5f6(uint8_t *ch)
{
    fn_01e2f53e(ch);
}

/* sub_01e2f642 (10_text1_tu11.S:7287) — post message to btstack taskq */
void fn_01e2f642(uint32_t kind, uint32_t arg1, uint32_t arg2)
{
    uint32_t words = (arg2 + 3u) >> 2;
    for (;;) {
        int ret;
        if (kind == 2u) {
            int msg[2];
            msg[0] = (int)arg1;
            msg[1] = (int)arg2;
            ret = rom_os_taskq_post_type(ro_01e37895, 4194306, 2, msg);
        } else if (kind == 4u) {
            ret = rom_os_taskq_post_type(ro_01e37895, 4194305, (int)words,
                                         (int *)(uintptr_t)arg1);
        } else {
            return;
        }
        if (ret != 21) {
            return;
        }
        if ((btstack_read_icfg() & 0xFFu) != 0u) {
            return;
        }
        if (rom_strcmp(fn_020056a8(), ro_01e37895) == 0) {
            return;
        }
        rom_os_time_dly(2u);
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame fragments */
void fn_01e2c672(void) {}
void fn_01e2c680(void) {}
void fn_01e2c726(void) {}
void fn_01e2c734(void) {}
void fn_01e2f5e4(void) {}

#else
typedef int tk5_ble_btstack_task_host_stub_t;
#endif /* !TK5_HOST_TEST */

/* JieLi SDK device manager, printf core, syscfg (cfg_tool.bin + btif),
 * app_core state machine, and early boot_info/main entry.
 *
 * Dissolves all 39 remaining gates of asm/reloc/10_text1_tu16.S (the other 9
 * gates already live in src/power/fuel_lut.c and src/storage/userlog_geom.c).
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#ifndef TK5_HOST_TEST

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

/* --- External rodata & embedded device/syscfg tables --- */
extern const uint8_t emb_01e32238[]; /* device node table start (12B stride) */
extern const uint8_t emb_01e32244[]; /* device node table end */

extern const uint8_t ro_01e35e68[]; /* syscfg ops: btif (28B) */
extern const uint8_t ro_01e35e84[]; /* syscfg ops: vm (28B) */
extern const uint8_t ro_01e35ea0[]; /* syscfg ops: cfg_tool.bin (28B) */
extern const uint8_t ro_01e35ebc[]; /* syscfg ops table end sentinel */

extern const char ro_01e377df[]; /* "r" */
extern const char ro_01e3783c[]; /* "(null)" */
extern const char ro_01e37850[]; /* "mnt/sdfile/app/cfg_tool.bin" */
extern const char ro_01e3786c[]; /* "mnt/sdfile/app/btif" */
extern const char ro_01e378a8[]; /* "app_core" */

extern const uint8_t ro_01e385ba[]; /* btif key/len table (+4B past entry[0] id=102) */
extern const uint8_t ro_01e39140[]; /* cfg_tool indexed item 101 descriptor */

/* --- External functions --- */
extern uint16_t fn_01e01e62(const void *buf, uint32_t len);
extern int fn_01e01f10(uint32_t cmd, uint32_t addr);
extern void fn_01e1303c(void);
extern void fn_01e1340c(void);
extern void *fn_01e32b3a(uint32_t size);
extern void fn_01e32b90(void *ptr);
extern void fn_01e34224(void (*entry)(void), void *arg, const char *name);
extern void *fn_01e34288(const char *path, const char *mode);
extern void fn_01e34376(void *fp, void *attr);
extern uint32_t fn_01e343ac(uint32_t v);
extern int fn_01e343fe(void *fp, int off, int origin);
extern int fn_01e3444a(void *fp);
extern uint32_t fn_01e344d4(void *fp, const void *buf, uint32_t len);
extern int32_t fn_01e34eee(uint8_t **pp);
extern uint32_t fn_01e34f22(uint8_t **cursor_slot, uint32_t lim, uint32_t byte);
extern uint32_t fn_01e34f40(uint8_t **cursor_slot, uint32_t lim, const char *str,
                            int32_t width, uint32_t flags);
extern uint32_t fn_01e34fd0(uint8_t **cursor_slot, uint32_t lim, uint32_t value,
                            uint32_t base, uint32_t signed_en, int32_t width,
                            uint32_t flags, int32_t alpha_off);
extern uint32_t fn_01e35c3a(const uint8_t *a, const uint8_t *b);
extern void fn_01e35d8a(void);

extern const char *fn_020056a8(void);
extern void fn_02005860(void);
extern void fn_02005864(void);
extern void fn_0200587e(void);

static inline uint32_t dev_read_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

/* =========================================================================
 * 1. Device Core (fn_01e34e44, fn_01e34e9c, fn_01e34ec0)
 * ========================================================================= */

void *fn_01e34e44(const char *name, void *arg)
{
    uintptr_t cur = (uintptr_t)emb_01e32238;
    const uintptr_t end = (uintptr_t)emb_01e32244;
    void *dev = NULL;

    while (cur < end) {
        const uint8_t *node = (const uint8_t *)cur;
        const uint8_t *node_name = *(const uint8_t *const *)(node + 0);

        if (fn_01e35c3a(node_name, (const uint8_t *)name) == 0u) {
            const uint8_t *ops = *(const uint8_t *const *)(node + 4);
            int (*open_fn)(const char *, void **, void *) =
                *(int (*const *)(const char *, void **, void *))(ops + 8);
            if (open_fn(name, &dev, arg) != 0)
                return NULL;
            {
                uint8_t *d = (uint8_t *)dev;
                *(const void **)(d + 8) = *(const void *const *)(node + 4);
                fn_02005860();
                __asm__ volatile("csync" ::: "memory");
                *(uint32_t *)(d + 0) = *(uint32_t *)(d + 0) + 1u;
                fn_02005864();
            }
            return dev;
        }
        cur += 12u;
    }
    return NULL;
}

void fn_01e34e9c(void *dev)
{
    uint8_t *d = (uint8_t *)dev;
    uint32_t ref;

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");
    ref = *(uint32_t *)(d + 0) - 1u;
    *(uint32_t *)(d + 0) = ref;
    fn_02005864();
    if (ref == 0u) {
        const uint8_t *ops = *(const uint8_t *const *)(d + 8);
        void (*close_fn)(void *) = *(void (*const *)(void *))(ops + 28);
        if (close_fn != NULL)
            close_fn(dev);
    }
}

void fn_01e34ec0(void)
{
    uintptr_t cur = (uintptr_t)emb_01e32238;
    const uintptr_t end = (uintptr_t)emb_01e32244;

    while (cur < end) {
        const uint8_t *node = (const uint8_t *)cur;
        const uint8_t *ops = *(const uint8_t *const *)(node + 4);
        if (ops != NULL) {
            int (*init_fn)(const void *, void *) =
                *(int (*const *)(const void *, void *))(ops + 4);
            if (init_fn != NULL) {
                void *priv = *(void *const *)(node + 8);
                if (init_fn(node, priv) != 0)
                    fn_0200587e();
            }
        }
        cur += 12u;
    }
}

/* =========================================================================
 * 2. Printf / Formatter Core (fn_01e35084, fn_01e352c6, fn_01e352f4, fn_01e3530e)
 * ========================================================================= */

int fn_01e35084(char **p_dst, char *end, const char *fmt, void *ap)
{
    uint8_t **out_p = (uint8_t **)p_dst;
    uint32_t lim = (uint32_t)(uintptr_t)end;
    uint8_t *p = (uint8_t *)(uintptr_t)fmt;
    uint32_t *vp = (uint32_t *)ap;
    uint32_t total = 0u;

    for (;;) {
        uint8_t ch = *p;
        uint32_t flags;
        int32_t width;

        if (ch == 0u)
            break;
        if (ch != (uint8_t)'%') {
            total += fn_01e34f22(out_p, lim, (uint32_t)(int32_t)(int8_t)ch);
            p++;
            continue;
        }

        p++;
        ch = *p;
        if (ch == (uint8_t)'%') {
            total += fn_01e34f22(out_p, lim, (uint32_t)'%');
            p++;
            continue;
        }
        if (ch == 0u)
            break;

        flags = 0u;
        if (ch == (uint8_t)'-') {
            flags = 1u;
            p++;
            ch = *p;
        }
        while (ch == (uint8_t)'0') {
            flags |= 2u;
            p++;
            ch = *p;
        }

        width = -1;
        if ((uint8_t)(ch - (uint8_t)'0') <= 9u) {
            width = fn_01e34eee(&p);
            ch = *p;
        }

        if (ch == (uint8_t)'.') {
            p++;
            ch = *p;
            if ((uint8_t)(ch - (uint8_t)'0') <= 9u) {
                (void)fn_01e34eee(&p);
            } else if (ch == (uint8_t)'*') {
                p++;
                vp++;
            }
        }

        ch = *p;
        switch (ch) {
        case (uint8_t)'c': {
            char tmp[2];
            tmp[0] = (char)(*vp++);
            tmp[1] = '\0';
            total += fn_01e34f40(out_p, lim, tmp, width, flags);
            p++;
            break;
        }
        case (uint8_t)'s': {
            const char *s = (const char *)(uintptr_t)(*vp++);
            if (s == NULL)
                s = ro_01e3783c;
            total += fn_01e34f40(out_p, lim, s, width, flags);
            p++;
            break;
        }
        case (uint8_t)'d':
            total += fn_01e34fd0(out_p, lim, *vp++, 10u, 1u, width, flags, 'a');
            p++;
            break;
        case (uint8_t)'u':
            total += fn_01e34fd0(out_p, lim, *vp++, 10u, 0u, width, flags, 'a');
            p++;
            break;
        case (uint8_t)'x':
        case (uint8_t)'p':
            total += fn_01e34fd0(out_p, lim, *vp++, 16u, 0u, width, flags, 'a');
            p++;
            break;
        case (uint8_t)'X':
            total += fn_01e34fd0(out_p, lim, *vp++, 16u, 0u, width, flags, 'A');
            p++;
            break;
        case (uint8_t)'L':
            if (p[1] == (uint8_t)'X') {
                total += fn_01e34fd0(out_p, lim, *vp++, 16u, 0u, width, flags, 'A');
                p += 2;
            } else {
                p++;
            }
            break;
        case (uint8_t)'l': {
            uint8_t c1 = p[1];
            if (c1 == (uint8_t)'d') {
                total += fn_01e34fd0(out_p, lim, *vp++, 10u, 1u, width, flags, 'a');
                p += 2;
            } else if (c1 == (uint8_t)'u') {
                total += fn_01e34fd0(out_p, lim, *vp++, 10u, 0u, width, flags, 'a');
                p += 2;
            } else if (c1 == (uint8_t)'x') {
                total += fn_01e34fd0(out_p, lim, *vp++, 16u, 0u, width, flags, 'a');
                p += 2;
            } else if (c1 == (uint8_t)'l') {
                uint8_t c2 = p[2];
                if (c2 == (uint8_t)'d' || c2 == (uint8_t)'u') {
                    uint32_t lo = vp[0];
                    vp += 2;
                    total += fn_01e34fd0(out_p, lim, lo, 10u,
                                         (c2 == (uint8_t)'d') ? 1u : 0u,
                                         width, flags, 'a');
                    p += 3;
                } else {
                    p++;
                }
            } else {
                p++;
            }
            break;
        }
        default:
            if (ch == 0u)
                goto done;
            p++;
            break;
        }
    }

done:
    if (out_p != NULL)
        **out_p = 0u;
    return (int)total;
}

int tk5_userlog_fmt_352e4(char **p_dst, char *end, const char *fmt, void *ap)
    __attribute__((alias("fn_01e35084")));

int fn_01e352c6(char *dst, const char *fmt, ...)
{
    va_list ap;
    char *local = dst;
    int ret;

    va_start(ap, fmt);
    ret = fn_01e35084(&local, NULL, fmt, (void *)ap);
    va_end(ap);
    return ret;
}

int tk5_userlog_fmt_352c6(char *dst, const char *fmt, ...)
    __attribute__((alias("fn_01e352c6")));

int fn_01e352f4(char *dst, int len, const char *fmt, ...)
{
    va_list ap;
    char *local = dst;
    int ret;

    va_start(ap, fmt);
    ret = fn_01e35084(&local, dst + len, fmt, (void *)ap);
    va_end(ap);
    return ret;
}

int fn_01e3530e(const char *fmt, void *ap)
{
    return fn_01e35084(NULL, NULL, fmt, ap);
}

/* =========================================================================
 * 3. Syscfg Dispatcher (fn_01e35320, fn_01e3538e, fn_01e353b8, fn_01e35482)
 * ========================================================================= */

int fn_01e35320(uint32_t item_id, void *buf, uint32_t len)
{
    const uint8_t *ops = NULL;

    if ((uint16_t)(item_id - 1u) < 49u || (uint16_t)(item_id - 50u) < 50u) {
        ops = ro_01e35e84;
    } else if ((uint16_t)(item_id - 512u) < 189u) {
        ops = ro_01e35ea0;
    } else {
        uintptr_t cur = (uintptr_t)ro_01e35e68;
        const uintptr_t end = (uintptr_t)ro_01e35ebc;
        while (cur < end) {
            const uint8_t *cand = (const uint8_t *)cur;
            int (*check_fn)(uint32_t) = *(int (*const *)(uint32_t))(cand + 4);
            if (check_fn != NULL && check_fn(item_id) == 1) {
                ops = cand;
                break;
            }
            cur += 28u;
        }
    }

    if (ops != NULL) {
        int (*write_fn)(uint32_t, void *, uint32_t) =
            *(int (*const *)(uint32_t, void *, uint32_t))(ops + 12);
        if (write_fn != NULL)
            return write_fn(item_id, buf, len);
    }
    return 0;
}

int fn_01e3538e(const void *ops_ptr, uint32_t item_id, void *buf, uint32_t len)
{
    const uint8_t *ops = (const uint8_t *)ops_ptr;
    int (*check_fn)(uint32_t) = *(int (*const *)(uint32_t))(ops + 4);

    if (check_fn != NULL && check_fn(item_id) == 1) {
        int (*read_fn)(uint32_t, void *, uint32_t) =
            *(int (*const *)(uint32_t, void *, uint32_t))(ops + 8);
        if (read_fn != NULL)
            return read_fn(item_id, buf, len);
    }
    return 0;
}

int fn_01e353b8(uint32_t item_id, void *buf, uint32_t len)
{
    const uint8_t *fallback;

    if (item_id == 102u) {
        const volatile uint8_t *bi =
            (const volatile uint8_t *)(uintptr_t)TK5_RAM_BOOT_INFO_START;
        uint8_t zeros = 0u;
        uint32_t i;

        if (len < 6u)
            return 0;
        for (i = 0u; i < 6u; i++) {
            if (bi[32u + i] == 0u)
                zeros++;
        }
        if (zeros != 6u) {
            const void *mac_ptr = (const void *)(uintptr_t)(TK5_RAM_BOOT_INFO_START + 32u);
            uint16_t crc = fn_01e01e62(mac_ptr, 6u);
            uint16_t stored_be =
                (uint16_t)(((uint16_t)bi[38] << 8) | (uint16_t)bi[39]);
            if (crc == stored_be) {
                rom_memcpy(buf, mac_ptr, 6u);
                return 6;
            }
        }
    }

    if ((uint16_t)(item_id - 1u) < 49u || (uint16_t)(item_id - 50u) < 50u) {
        fallback = ro_01e35e84;
    } else if ((uint16_t)(item_id - 512u) < 189u) {
        fallback = ro_01e35ea0;
    } else {
        uintptr_t cur = (uintptr_t)ro_01e35e68;
        const uintptr_t end = (uintptr_t)ro_01e35ebc;
        fallback = ro_01e35ea0;
        while (cur < end) {
            const uint8_t *cand = (const uint8_t *)cur;
            int (*check_fn)(uint32_t) = *(int (*const *)(uint32_t))(cand + 4);
            if (check_fn != NULL && check_fn(item_id) == 1) {
                int r = fn_01e3538e(cand, item_id, buf, len);
                if (r > 0)
                    return r;
                break;
            }
            cur += 28u;
        }
    }

    return fn_01e3538e(fallback, item_id, buf, len);
}

int tk5_fatfs_call_353b8(uint32_t item_id, void *buf, uint32_t len)
    __attribute__((alias("fn_01e353b8")));

int fn_01e35482(void)
{
    uintptr_t cur = (uintptr_t)ro_01e35e68;
    const uintptr_t end = (uintptr_t)ro_01e35ebc;

    while (cur < end) {
        const uint8_t *ops = (const uint8_t *)cur;
        void (*init_fn)(void) = *(void (*const *)(void))(ops + 0);
        if (init_fn != NULL)
            init_fn();
        cur += 28u;
    }
    return 0;
}

/* =========================================================================
 * 4. cfg_tool.bin Syscfg Backend (fn_01e354a4 .. fn_01e3571e)
 * ========================================================================= */

void *fn_01e354a4(const char *path)
{
    return fn_01e34288(path, ro_01e377df);
}

int fn_01e354b2(void)
{
    uint32_t attr_w[9];
    void *fp;
    uint8_t *ctx = g_ram_3504;
    const uint8_t *btif;
    uint32_t btif_len;
    uint32_t hdr;
    uint32_t item_len;

    rom_memset(attr_w, 0, sizeof(attr_w));
    fp = fn_01e354a4(ro_01e37850);
    if (fp == NULL)
        return -256;

    fn_01e34376(fp, attr_w);
    ctx[0] = 1u;
    *(uint32_t *)(ctx + 4) = attr_w[2] + 4u;
    *(uint32_t *)(ctx + 8) = attr_w[1] - 4u;
    fn_01e3444a(fp);

    ctx[12] = 0u;
    fp = fn_01e354a4(ro_01e3786c);
    if (fp == NULL)
        return -256;

    fn_01e34376(fp, attr_w);
    fn_01e3444a(fp);

    btif = (const uint8_t *)(uintptr_t)(attr_w[2] + 512u);
    *(const uint8_t **)(ctx + 16) = btif;
    btif_len = dev_read_le32(btif);
    if ((btif_len - 1u) > 2047u)
        return 0;

    hdr = dev_read_le32(btif + 4);
    item_len = hdr >> 20;
    if (item_len > 800u)
        return 0;

    if ((fn_01e01e62(btif + 8, item_len) & 0xFFu) != (hdr & 0xFFu))
        return 0;

    ctx[12] = 1u;
    *(const uint8_t **)(ctx + 16) = btif + 4;
    *(uint32_t *)(ctx + 20) = btif_len;
    return 0;
}

int fn_01e3557a(uint32_t base_addr, uint32_t size, void *item_ptr)
{
    uint8_t *item = (uint8_t *)item_ptr;
    const uint8_t *p = (const uint8_t *)(uintptr_t)base_addr;
    const uint8_t *end = p + size;
    uint16_t want_id = *(const uint16_t *)(item + 0);

    do {
        uint32_t hdr = dev_read_le32(p);
        uint32_t len = hdr >> 20;
        if (len > 800u)
            return -249;
        if (((hdr >> 8) & 0xFFFu) == want_id) {
            const uint8_t *payload = p + 4;
            if ((fn_01e01e62(payload, len) & 0xFFu) != (hdr & 0xFFu))
                return -253;
            *(uint16_t *)(item + 2) = (uint16_t)len;
            *(const uint8_t **)(item + 4) = payload;
            return 0;
        }
        p += len + 4u;
    } while (p < end);

    return -251;
}

void fn_01e355ba(void) {}
void fn_01e355d8(void) {}

int fn_01e355da(void *item_ptr)
{
    const uint8_t *ctx = g_ram_3504;

    if (ctx[12] == 1u) {
        if (fn_01e3557a(*(const uint32_t *)(ctx + 16),
                        *(const uint32_t *)(ctx + 20), item_ptr) == 0)
            return 0;
    }
    return fn_01e3557a(*(const uint32_t *)(ctx + 4),
                       *(const uint32_t *)(ctx + 8), item_ptr);
}

void fn_01e355fe(void) {}

int fn_01e35602(uint32_t id, void *buf, uint32_t buf_len, uint32_t index,
                uint32_t ptr_mode)
{
    const uint8_t *desc = ro_01e39140;
    uint32_t item_w[2];
    uint8_t *item = (uint8_t *)item_w;
    uint32_t elem_len;
    int r;
    const uint8_t *slot;
    uint8_t valid;

    if (id != 101u)
        return -251;
    if (desc[4] <= index)
        return -250;
    elem_len = *(const uint16_t *)(desc + 2);
    if (elem_len > buf_len)
        return -254;

    *(uint16_t *)(item + 0) = 101u;
    r = fn_01e355da(item);
    if (r != 0)
        return r;

    slot = *(const uint8_t *const *)(item + 4);
    slot += ((uint32_t)(uint16_t)(elem_len + 1u)) * index;
    valid = *slot++;
    if (valid == 0u)
        return -251;
    if (elem_len > buf_len)
        return -254;

    if (ptr_mode == 1u) {
        *(const uint8_t **)buf = slot;
    } else {
        rom_memcpy(buf, slot, elem_len);
    }
    return (int)elem_len;
}

void fn_01e35644(void) {}

int fn_01e3568a(uint32_t id, void *buf, uint32_t len)
{
    uint32_t item_w[2];
    uint8_t *item = (uint8_t *)item_w;
    int r;
    uint32_t ilen;

    if (id == 101u)
        return fn_01e35602(101u, buf, len, 0u, 0u);

    *(uint16_t *)(item + 0) = (uint16_t)id;
    r = fn_01e355da(item);
    if (r != 0)
        return r;
    ilen = *(const uint16_t *)(item + 2);
    if (ilen > len)
        return -254;
    rom_memcpy(buf, *(const void *const *)(item + 4), ilen);
    return (int)ilen;
}

int fn_01e356ca(uint32_t id, void *buf, uint32_t len, uint32_t index)
{
    return fn_01e35602(id, buf, len, index, 0u);
}

void *fn_01e356d8(uint32_t id, uint16_t *len_out)
{
    void *ptr = NULL;

    *len_out = 0u;
    if (id == 101u) {
        int r = fn_01e35602(101u, &ptr, 65535u, 0u, 1u);
        if (r > 0)
            *len_out = (uint16_t)r;
        return ptr;
    } else {
        uint32_t item_w[2];
        uint8_t *item = (uint8_t *)item_w;
        *(uint16_t *)(item + 0) = (uint16_t)id;
        if (fn_01e355da(item) == 0) {
            *len_out = *(const uint16_t *)(item + 2);
            ptr = *(void *const *)(item + 4);
        }
        return ptr;
    }
}

void fn_01e3571e(void *fp)
{
    if (fp != NULL)
        fn_01e3444a(fp);
}

/* =========================================================================
 * 5. btif Syscfg Backend (fn_01e35728 .. fn_01e358ae)
 * ========================================================================= */

int fn_01e35728(void *item_ptr)
{
    uint8_t *item = (uint8_t *)item_ptr;
    uint16_t want_id = *(const uint16_t *)(item + 0);
    uintptr_t p = (uintptr_t)ro_01e385ba;
    uint32_t off = 0u;
    uint32_t key = 102u;

    do {
        /* Stock reads h[p - 2]: entry[0] (id=102, len=6) sits at ro_01e385ba - 4. */
        uint16_t len = *(const uint16_t *)(p - 2u);
        if (key == want_id) {
            *(uint16_t *)(item + 2) = len;
            *(uint32_t *)(item + 4) = off;
            return 1;
        }
        key = *(const uint16_t *)p;
        p += 4u;
        off += (uint32_t)len + 4u;
    } while (key != 0u);

    return 0;
}

void fn_01e3574c(void) {}

int fn_01e35754(void *item_ptr)
{
    uint8_t *item = (uint8_t *)item_ptr;
    const uint8_t *base;
    const uint8_t *rec;
    uint32_t hdr;
    uint32_t want_len;

    if (fn_01e35728(item) == 0)
        return -245;

    base = *(const uint8_t *const *)(g_ram_351c + 0);
    rec = base + *(const uint32_t *)(item + 4);
    hdr = dev_read_le32(rec);
    if (hdr == 0xFFFFFFFFu)
        return -248;

    want_len = *(const uint16_t *)(item + 2);
    if (want_len != (hdr >> 20))
        return -243;

    if ((fn_01e01e62(rec + 4, want_len) & 0xFFu) != (hdr & 0xFFu))
        return -243;

    *(const uint8_t **)(item + 4) = rec + 4;
    return 0;
}

int fn_01e357b0(void)
{
    uint32_t attr_w[9];
    uint32_t item_w[2];
    void *fp;
    uintptr_t p;
    uint32_t key;

    rom_os_mutex_create(g_ram_3520);
    fp = fn_01e354a4(ro_01e3786c);
    if (fp == NULL)
        return -246;

    rom_memset(attr_w, 0, sizeof(attr_w));
    fn_01e34376(fp, attr_w);
    *(uint32_t *)(g_ram_351c + 0) = attr_w[2];
    fn_01e3571e(fp);

    p = (uintptr_t)ro_01e385ba;
    key = 102u;
    do {
        int r;
        *(uint16_t *)item_w = (uint16_t)key;
        r = fn_01e35754(item_w);
        if (r != -248 && r != 0) {
            uint32_t addr = fn_01e343ac(*(const uint32_t *)(g_ram_351c + 0));
            uint8_t flag = tk5_boot_info()->flash_cfg_byte;
            uint32_t cmd = (flag == 1u) ? 204u : 200u;
            fn_01e01f10(cmd, addr);
            if (flag == 1u)
                fn_01e01f10(cmd, addr + 256u);
        }
        key = *(const uint16_t *)p;
        p += 4u;
    } while (key != 0u);

    return 0;
}

int fn_01e35848(uint32_t id)
{
    uintptr_t p = (uintptr_t)ro_01e385ba;
    uint32_t key = 102u;

    do {
        if (key == id)
            return 1;
        key = *(const uint16_t *)p;
        p += 4u;
    } while (key != 0u);

    return 0;
}

void fn_01e3585e(void) {}

int fn_01e35862(uint32_t id, void *buf, uint32_t len)
{
    uint32_t item_w[2];
    uint8_t *item = (uint8_t *)item_w;
    int r;

    item_w[0] = 0u;
    item_w[1] = 0u;
    *(uint16_t *)(item + 0) = (uint16_t)id;

    rom_os_mutex_pend(g_ram_3520, -1);
    r = fn_01e35754(item);
    if (r == 0) {
        uint32_t ilen = *(const uint16_t *)(item + 2);
        if (ilen > len) {
            r = -241;
        } else {
            rom_memcpy(buf, *(const void *const *)(item + 4), ilen);
            r = (int)ilen;
        }
    }
    rom_os_mutex_post(g_ram_3520);
    return r;
}

int fn_01e358ae(uint32_t id, const void *buf, uint32_t len)
{
    uint32_t item_w[2];
    uint8_t *item = (uint8_t *)item_w;
    uint32_t slot_len;
    uint32_t copy_len;
    uint32_t total_len;
    uint8_t *tmp;
    void *fp;
    int ret;

    rom_os_mutex_pend(g_ram_3520, -1);
    *(uint16_t *)(item + 0) = (uint16_t)id;
    if (fn_01e35754(item) != -248) {
        rom_os_mutex_post(g_ram_3520);
        return -247;
    }

    fn_01e35728(item);
    slot_len = *(const uint16_t *)(item + 2);
    copy_len = (len > slot_len) ? slot_len : len;
    total_len = slot_len + 4u;

    tmp = (uint8_t *)fn_01e32b3a(total_len);
    if (tmp == NULL) {
        rom_os_mutex_post(g_ram_3520);
        return -240;
    }

    fp = fn_01e354a4(ro_01e3786c);
    if (fp == NULL) {
        ret = -246;
    } else {
        uint32_t hdr;
        uint16_t crc;

        rom_memset(tmp, 0, total_len);
        hdr = (((uint32_t)(*(const uint16_t *)(item + 0)) << 8) & 0x000FFF00u) |
              ((slot_len & 0xFFFu) << 20);
        rom_memcpy(tmp + 4, buf, copy_len);
        crc = fn_01e01e62(tmp + 4, slot_len & 0xFFFF0FFFu);
        tmp[0] = (uint8_t)crc;
        tmp[1] = (uint8_t)(hdr >> 8);
        tmp[2] = (uint8_t)(hdr >> 16);
        tmp[3] = (uint8_t)(hdr >> 24);

        fn_01e343fe(fp, (int)(*(const uint32_t *)(item + 4)), 0);
        ret = (fn_01e344d4(fp, tmp, total_len) == total_len) ? (int)copy_len : -242;
    }

    fn_01e32b90(tmp);
    fn_01e3571e(fp);
    rom_os_mutex_post(g_ram_3520);
    return ret;
}

/* =========================================================================
 * 6. App Core State Machine (fn_01e359a0 .. fn_01e35c20)
 * ========================================================================= */

static inline int app_call_sm(uint8_t *app, uint32_t state, void *intent)
{
    const uint8_t *ops = *(const uint8_t *const *)(app + 28);
    int (*sm)(void *, uint32_t, void *) =
        *(int (*const *)(void *, uint32_t, void *))(ops + 0);
    return sm(app, state, intent);
}

void *fn_01e359a0(void)
{
    uint8_t *head = g_ram_0a40;
    uint8_t *first;

    rom_os_mutex_pend(g_ram_334c, 0);
    first = *(uint8_t **)(head + 0);
    rom_os_mutex_post(g_ram_334c);
    return (first == head) ? NULL : (first - 16);
}

int fn_01e359ce(void *intent_ptr)
{
    uint8_t *intent = (uint8_t *)intent_ptr;
    uint8_t *head = g_ram_0a40;
    uint8_t *first;
    uint8_t *cur;
    uint8_t *target = NULL;
    uint32_t action;
    int ret = 0;

    rom_os_mutex_pend(g_ram_334c, 0);
    first = *(uint8_t **)(head + 0);
    cur = (first == head) ? NULL : (first - 16);
    action = *(const uint32_t *)(intent + 4);

    if (action == 0x0A1B2C01u) {
        (void)app_call_sm(cur, 4u, NULL);
        cur[0] = 4u;
        goto out;
    }

    if (action == 0x0A1B2C00u) {
        uint8_t *n;
        uint8_t *p;

        if (cur == NULL) {
            ret = -22;
            goto out;
        }
        n = *(uint8_t **)(cur + 16);
        p = *(uint8_t **)(cur + 20);
        *(uint8_t **)(n + 4) = p;
        *(uint8_t **)(p + 0) = n;
        *(uint8_t **)(cur + 16) = cur + 16;
        *(uint8_t **)(cur + 20) = cur + 16;

        (void)app_call_sm(cur, 4u, NULL);
        (void)app_call_sm(cur, 5u, NULL);
        cur[0] = 5u;

        first = *(uint8_t **)(head + 0);
        if (first == head) {
            ret = 0;
            goto out;
        }
        target = first - 16;
    } else {
        uintptr_t pos = (uintptr_t)g_ram_1108;
        const uintptr_t end = (uintptr_t)g_ram_1148;
        const char *want_name = *(const char *const *)(intent + 0);

        while (pos < end) {
            uint8_t *cand = (uint8_t *)pos;
            if (want_name != NULL) {
                if (rom_strcmp(*(const char *const *)(cand + 12), want_name) == 0) {
                    target = cand;
                    break;
                }
            } else {
                if (((*(const uint32_t *)(cand + 4) & action) >> 12) != 0u) {
                    target = cand;
                    break;
                }
            }
            pos += 32u;
        }

        if (target == NULL) {
            ret = -22;
            goto out;
        }
        if (cur == target) {
            ret = app_call_sm(cur, 1u, intent);
            goto out;
        }
        if (cur != NULL) {
            ret = app_call_sm(cur, 2u, intent);
            if (ret != 0)
                goto out;
            cur[0] = 2u;
        }
    }

    if (target[0] == 2u) {
        ret = app_call_sm(target, 3u, NULL);
        target[0] = 1u;
        if (ret != 0)
            goto rollback;
    } else if (target[0] == 5u) {
        ret = app_call_sm(target, 0u, NULL);
        if (ret != 0)
            goto rollback;
    }

    if (*(const uint32_t *)(intent + 4) != 0x0A1B2C00u) {
        ret = app_call_sm(target, 1u, intent);
        if (ret != 0)
            goto rollback;
    }

    {
        uint8_t *n = *(uint8_t **)(target + 16);
        uint8_t *p = *(uint8_t **)(target + 20);
        uint8_t *old_first;

        target[0] = 1u;
        *(uint8_t **)(n + 4) = p;
        *(uint8_t **)(p + 0) = n;

        old_first = *(uint8_t **)(head + 0);
        *(uint8_t **)(old_first + 4) = target + 16;
        *(uint8_t **)(target + 16) = old_first;
        *(uint8_t **)(target + 20) = head;
        *(uint8_t **)(head + 0) = target + 16;
        ret = 0;
        goto out;
    }

rollback:
    if (cur != NULL) {
        (void)app_call_sm(cur, 3u, NULL);
        cur[0] = 1u;
    }

out:
    rom_os_mutex_post(g_ram_334c);
    return ret;
}

void fn_01e35b68(void *intent)
{
    int status = -14;
    void *sem;
    int msg[4];
    uint16_t *seq = (uint16_t *)(void *)g_ram_339c;
    int r;

    if (rom_strcmp(fn_020056a8(), ro_01e378a8) == 0) {
        (void)fn_01e359ce(intent);
        return;
    }

    sem = fn_01e32b3a(80u);
    if (sem == NULL)
        fn_0200587e();
    rom_os_sem_create(sem, 0);

    msg[0] = 32;
    msg[1] = (int)(uintptr_t)intent;
    msg[2] = (int)(uintptr_t)sem;
    msg[3] = (int)(uintptr_t)&status;

    for (;;) {
        r = rom_os_taskq_post_type(ro_01e378a8,
                                   (int)((uint32_t)(*seq) | 0x00400000u),
                                   4, msg);
        if (r != 21)
            break;
        rom_os_time_dly(1u);
    }

    if (r == 0) {
        for (;;) {
            if (rom_os_sem_pend(sem, 200) == 0)
                break;
            if (rom_os_taskq_del_type(ro_01e378a8,
                                      (int)((uint32_t)(*seq) | 0x00400000u)) == 0)
                break;
            if (rom_os_sem_pend(sem, 0) == 0)
                break;
        }
        fn_01e32b90(sem);
    }
    *seq = (uint16_t)(*seq + 1u);
}

void fn_01e35c02(void *event)
{
    uint8_t *head = g_ram_0a40;
    uint8_t *first = *(uint8_t **)(head + 0);

    if (first != head) {
        const uint8_t *ops = *(const uint8_t *const *)(first + 12);
        void (*ev_fn)(void *, void *) =
            *(void (*const *)(void *, void *))(ops + 4);
        if (ev_fn != NULL)
            ev_fn(first - 16, event);
    }
}

void fn_01e35c20(int *msg)
{
    if (msg[1] == 32) {
        int ret = fn_01e359ce((void *)(uintptr_t)msg[2]);
        *(int *)(uintptr_t)msg[4] = ret;
        rom_os_sem_post((void *)(uintptr_t)msg[3]);
    }
}

/* =========================================================================
 * 7. Boot Handoff & Main Entry (fn_01e35c70, fn_01e35c9a)
 * ========================================================================= */

/* Pure leaf called from _start before .bss/.data init — writes ROM-pinned 0x0800. */
void fn_01e35c70(const void *uboot_info)
{
    const uint8_t *u = (const uint8_t *)uboot_info;
    const uint8_t *sub = *(const uint8_t *const *)(u + 0);
    volatile tk5_boot_info_t *bi = tk5_boot_info();

    bi->flash_size = *(const uint32_t *)(u + 8);
    bi->sfc_base_addr = *(const uint32_t *)(u + 4);
    bi->flash_id = *(const uint32_t *)(sub + 8);
    bi->flash_cfg_byte = *(const uint8_t *)(sub + 13);
    bi->uboot_field_1c = *(const uint16_t *)(u + 12);
    bi->adc_vbg_cal = *(const uint16_t *)(u + 14);
    bi->uboot_field_24 = *(const uint32_t *)(u + 20);
    bi->uboot_field_20 = *(const uint32_t *)(u + 16);
}

void fn_01e35c9a(void)
{
    fn_01e1303c();
    rom_os_init();
    fn_01e1340c();
    fn_01e34224(fn_01e35d8a, NULL, ro_01e378a8);
    rom_os_start();
    for (;;) {
        __asm__ volatile("idle");
    }
}

#endif /* !TK5_HOST_TEST */

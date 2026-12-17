/*
 * TK5 SDK VFS & SDFile (appfs/res) layer.
 * Dissolves all remaining gates of asm/reloc/10_text1_tu15.S into native C.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

extern const uint8_t __rodata_start[];
extern const uint8_t ro_01e35e20[];
extern const char ro_01e37805[]; /* "app_area_head" */
extern const char ro_01e37813[]; /* "EXT_RESERVED" */
extern const char ro_01e37820[]; /* "res" */
extern const char ro_01e37824[]; /* "vm" */
extern const char ro_01e37827[]; /* "mnt/sdfile" */
extern const char ro_01e3782b[]; /* "sdfile" */
extern const char ro_01e37832[]; /* "app" */
extern const char ro_01e378a8[]; /* first task_info name */
extern const uint8_t ro_01e381b6[]; /* &task_info[0].stack_size */

extern void fn_01e01e14(void *dst, uint32_t addr, uint32_t len);
extern uint32_t fn_01e01e62(const void *buf, uint32_t len);
extern void fn_01e01f10(uint32_t cmd, void *arg);
extern uint32_t fn_01e020d0(const void *buf, uint32_t len, uint32_t addr);
extern uint32_t fn_01e023bc(uint32_t cmd, uint32_t addr);
extern void fn_01e1304a(uint32_t arg);
extern void *fn_01e32b3a(uint32_t size);
extern void *fn_01e32b44(uint32_t size);
extern int32_t fn_01e32b60(void (*entry)(void), void *arg, uint32_t prio,
                           uint32_t stack_size, uint32_t qsize,
                           const char *name);
extern void fn_01e32b90(void *ptr);
extern void *fn_01e34e44(const char *name, void *arg);
extern void fn_01e34e9c(void *dev);
extern void fn_02005860(void);
extern void fn_02005864(void);
extern void fn_0200587e(void);

void fn_01e34e34(uint8_t *dev);

void fn_01e34224(void (*entry)(void), void *arg, const char *name)
{
    const uint8_t *p = ro_01e381b6;
    const char *cur = ro_01e378a8;

    while (rom_strcmp(cur, name) != 0) {
        cur = *(const char *const *)(p + 6);
        p += 12;
        if (cur == (const char *)0) {
            fn_0200587e();
            return;
        }
    }
    if (fn_01e32b60(entry, arg, (uint32_t)p[-2],
                    (uint32_t)(*(const uint16_t *)(p + 0)),
                    (uint32_t)(*(const uint16_t *)(p + 2)), name) != 0) {
        fn_0200587e();
    }
}

int32_t fn_01e3426a(const char *name)
{
    return rom_os_task_del(name);
}

uint32_t fn_01e34272(void)
{
    uint32_t val = 0u;

    fn_01e01f10(103u, &val);
    return val;
}

void *fn_01e34288(const char *path, const char *mode)
{
    uint8_t *head = g_ram_0a6c;
    uint8_t *cur;
    uint8_t *mount = (uint8_t *)0;
    uint8_t *ret = (uint8_t *)0;

    fn_02005860();
    for (cur = *(uint8_t **)(head + 0); cur != head; cur = *(uint8_t **)(cur + 0)) {
        uint8_t *m = cur - 64;
        if (cur[92] != 0u) {
            const char *mp = *(const char **)(m + 4);
            if (rom_memcmp(mp, path, rom_strlen(mp)) == 0) {
                mount = m;
                break;
            }
        }
    }
    fn_02005864();
    if (mount == (uint8_t *)0)
        return (void *)0;

    {
        void *mtx = mount + 76;
        int rc = rom_os_mutex_pend(mtx, 0);
        if (mount[156] == 0u) {
            rom_os_mutex_post(mtx);
            return (void *)0;
        }
        if (rc != 0)
            return (void *)0;

        {
            const char *mp = *(const char **)(mount + 4);
            const char *rel = path + rom_strlen(mp) + 1;
            uint8_t *part = mount + 24;

            while (part != (uint8_t *)0) {
                const uint8_t *pname = part + 18;
                uint32_t i = 0u;
                uint8_t pc = pname[0];
                for (;;) {
                    if (pc != (uint8_t)rel[i])
                        break;
                    pc = pname[i + 1u];
                    i++;
                    if (pc == 0u)
                        goto found_part;
                }
                part = *(uint8_t **)(part + 0);
            }
        found_part:
            if (part != (uint8_t *)0) {
                uint8_t *fp;
                fn_02005860();
                fp = (uint8_t *)fn_01e32b3a(16u);
                if (fp != (uint8_t *)0)
                    *(void **)(fp + 0) = mount;
                fn_02005864();
                if (fp != (uint8_t *)0) {
                    uint8_t *ops;
                    typedef int32_t (*vfs_open_t)(void *, const char *, const char *);
                    vfs_open_t open_fn;

                    *(void **)(fp + 8) = part;
                    *(void **)(fp + 4) = mount + 12;
                    ops = *(uint8_t **)(mount + 8);
                    open_fn = *(vfs_open_t *)(ops + 24);
                    if (open_fn != (vfs_open_t)0) {
                        const char *sub = path + rom_strlen(*(const char **)(mount + 4))
                            + rom_strlen((const char *)(part + 18)) + 1;
                        if (open_fn(fp, sub, mode) != 0) {
                            fn_01e32b90(fp);
                            goto unlock_mtx;
                        }
                    }
                    fn_02005860();
                    __asm__ volatile("csync");
                    *(uint32_t *)(mount + 72) += 1u;
                    fn_02005864();
                    ret = fp;
                }
            }
        }
    unlock_mtx:
        rom_os_mutex_post(mtx);
    }
    return ret;
}

void fn_01e342cc(void) {}

void fn_01e34376(uint8_t *fp, uint8_t *attr)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    int rc = rom_os_mutex_pend(mount + 76, 0);

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] != 0u) {
        if (rc != 0)
            return;
        attr[0] = 0u;
        {
            uint8_t *ops = *(uint8_t **)(mount + 8);
            typedef void (*vfs_attr_t)(void *, void *);
            vfs_attr_t fn = *(vfs_attr_t *)(ops + 104);
            if (fn != (vfs_attr_t)0) {
                fn(fp, attr);
                mount = *(uint8_t **)(fp + 0);
            }
        }
    }
    rom_os_mutex_post(mount + 76);
}

void tk5_userlog_call_343ac(uint8_t *fp, uint8_t *attr)
    __attribute__((alias("fn_01e34376")));

uint32_t fn_01e343c0(uint8_t *fp, void *buf, uint32_t len)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    uint32_t ret = 0u;
    int rc = rom_os_mutex_pend(mount + 76, 0);

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] != 0u) {
        if (rc != 0)
            return 0u;
        {
            uint8_t *ops = *(uint8_t **)(mount + 8);
            typedef uint32_t (*vfs_rw_t)(void *, void *, uint32_t);
            vfs_rw_t fn = *(vfs_rw_t *)(ops + 28);
            if (fn != (vfs_rw_t)0) {
                ret = fn(fp, buf, len);
                mount = *(uint8_t **)(fp + 0);
            }
        }
    }
    rom_os_mutex_post(mount + 76);
    return ret;
}

uint32_t tk5_userlog_fatfs_write_344d4(uint8_t *fp, void *buf, uint32_t len)
    __attribute__((alias("fn_01e343c0")));

int32_t fn_01e343fe(uint8_t *fp, int32_t off, int32_t orig)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    int32_t ret = 0;
    int rc = rom_os_mutex_pend(mount + 76, 0);

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] == 0u) {
        rom_os_mutex_post(mount + 76);
        return -19;
    }
    if (rc != 0)
        return -19;
    {
        uint8_t *ops = *(uint8_t **)(mount + 8);
        typedef int32_t (*vfs_seek_t)(void *, int32_t, int32_t);
        vfs_seek_t fn = *(vfs_seek_t *)(ops + 40);
        if (fn != (vfs_seek_t)0) {
            ret = fn(fp, off, orig);
            mount = *(uint8_t **)(fp + 0);
        }
    }
    rom_os_mutex_post(mount + 76);
    return ret;
}

int32_t tk5_userlog_fatfs_read_343c0(uint8_t *fp, int32_t off, int32_t orig)
    __attribute__((alias("fn_01e343fe")));

int32_t fn_01e3444a(uint8_t *fp)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    int32_t rc = rom_os_mutex_pend(mount + 76, 0);
    uint32_t refs;

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] == 0u) {
        rom_os_mutex_post(mount + 76);
        mount = *(uint8_t **)(fp + 0);
        rc = -22;
    }
    {
        uint8_t *ops = *(uint8_t **)(mount + 8);
        typedef void (*vfs_close_t)(void *);
        vfs_close_t fn = *(vfs_close_t *)(ops + 72);
        if (fn != (vfs_close_t)0) {
            fn(fp);
            mount = *(uint8_t **)(fp + 0);
        }
    }
    if (*(uint8_t **)(mount + 12) != (uint8_t *)0)
        fn_01e34e34(*(uint8_t **)(mount + 12));
    if (rc == 0)
        rom_os_mutex_post((*(uint8_t **)(fp + 0)) + 76);

    mount = *(uint8_t **)(fp + 0);
    fn_02005860();
    __asm__ volatile("csync");
    refs = *(uint32_t *)(mount + 72) - 1u;
    *(uint32_t *)(mount + 72) = refs;
    fn_02005864();
    if (refs == 0u) {
        uint8_t *nxt;
        uint8_t *prv;
        uint8_t *ops;
        typedef void (*vfs_unmount_t)(void *);
        vfs_unmount_t um;

        fn_02005860();
        nxt = *(uint8_t **)(mount + 64);
        prv = *(uint8_t **)(mount + 68);
        *(uint8_t **)(nxt + 4) = prv;
        *(uint8_t **)(prv + 0) = nxt;
        *(uint8_t **)(mount + 64) = mount + 64;
        *(uint8_t **)(mount + 68) = mount + 64;
        fn_02005864();
        ops = *(uint8_t **)(mount + 8);
        um = *(vfs_unmount_t *)(ops + 8);
        if (um != (vfs_unmount_t)0)
            um(mount);
        fn_01e32b90(mount);
    }
    fn_01e32b90(fp);
    return rc;
}

uint32_t fn_01e344d4(uint8_t *fp, const void *buf, uint32_t len)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    uint32_t ret = 0u;
    int rc = rom_os_mutex_pend(mount + 76, 0);

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] != 0u) {
        if (rc != 0)
            return 0u;
        {
            uint8_t *ops = *(uint8_t **)(mount + 8);
            typedef uint32_t (*vfs_w_t)(void *, const void *, uint32_t);
            vfs_w_t fn = *(vfs_w_t *)(ops + 36);
            if (fn != (vfs_w_t)0) {
                ret = fn(fp, buf, len);
                mount = *(uint8_t **)(fp + 0);
            }
        }
    }
    rom_os_mutex_post(mount + 76);
    return ret;
}

uint32_t tk5_userlog_call_0418c(uint8_t *fp, const void *buf, uint32_t len)
    __attribute__((alias("fn_01e344d4")));

void fn_01e34512(uint8_t *fp)
{
    uint8_t *mount = *(uint8_t **)(fp + 0);
    int rc = rom_os_mutex_pend(mount + 76, 0);

    mount = *(uint8_t **)(fp + 0);
    if (mount[156] != 0u) {
        if (rc != 0)
            return;
        {
            uint8_t *ops = *(uint8_t **)(mount + 8);
            typedef void (*vfs_del_t)(void *);
            vfs_del_t fn = *(vfs_del_t *)(ops + 52);
            if (fn != (vfs_del_t)0) {
                fn(fp);
                mount = *(uint8_t **)(fp + 0);
            }
        }
    }
    rom_os_mutex_post(mount + 76);
}

int32_t fn_01e34546(const char *a, const char *b)
{
    uint8_t s1[17];
    uint8_t s2[17];
    uint32_t i;
    uint8_t star = 0u;

    s1[16] = 0u;
    rom_memcpy(s1, a, 16u);
    s2[16] = 0u;
    rom_memcpy(s2, b, 16u);
    for (i = 0u; i < 16u; i++) {
        if ((uint8_t)(s1[i] - (uint8_t)'a') <= 25u)
            s1[i] = (uint8_t)(s1[i] - 32u);
    }
    for (i = 0u; i < 16u; i++) {
        if ((uint8_t)(s2[i] - (uint8_t)'a') <= 25u)
            s2[i] = (uint8_t)(s2[i] - 32u);
    }
    for (i = 0u; i < 16u; i++) {
        uint8_t c1 = s1[i];
        if (star != 0u) {
            if (c1 == (uint8_t)'.')
                star = 0u;
        } else {
            uint8_t c2 = s2[i];
            if (c1 == c2) {
                if (c1 == 0u)
                    return 0;
            } else if (c2 == (uint8_t)'*') {
                star = 1u;
            } else {
                return (c2 == (uint8_t)'?') ? 0 : -1;
            }
        }
    }
    return 0;
}

void fn_01e345e8(void) {}

uint32_t fn_01e345f2(const char *name)
{
    uint32_t cur = *(uint32_t *)(g_ram_3cb0 + 264);
    uint32_t hdr_w[8];
    uint8_t *hdr = (uint8_t *)hdr_w;

    if (cur == 0u)
        return 0u;
    for (;;) {
        rom_memcpy(hdr, (const void *)(uintptr_t)cur, 32u);
        if (fn_01e34546((const char *)(hdr + 16), ro_01e37805) != 0
            && fn_01e34546((const char *)(hdr + 16), ro_01e37813) != 0) {
            return cur;
        }
        if (fn_01e34546(name, (const char *)(hdr + 16)) == 0)
            return cur;
        cur += hdr_w[2];
        if ((hdr_w[3] >> 16) != 0u)
            return 0u;
    }
}

void *fn_01e3464c(const char *dev_name, const char *path, const char *fs_type,
                  uint32_t cache_num, void *dev_arg)
{
    void *dev = (void *)0;
    uint8_t *mount;
    uintptr_t p;

    if (dev_name != (const char *)0) {
        dev = fn_01e34e44(dev_name, dev_arg);
        if (dev == (void *)0)
            return (void *)0;
    }
    mount = (uint8_t *)fn_01e32b44(160u);
    if (mount == (uint8_t *)0)
        return (void *)0;

    *(void **)(mount + 12) = dev;
    mount[156] = 1u;
    fn_02005860();
    __asm__ volatile("csync");
    *(uint32_t *)(mount + 72) = 1u;
    fn_02005864();
    rom_os_mutex_create(mount + 76);

    for (p = (uintptr_t)__rodata_start; p < (uintptr_t)ro_01e35e20; p += 116u) {
        const char *name = *(const char *const *)p;
        if (rom_strcmp(name, fs_type) == 0) {
            typedef int32_t (*vfs_mount_t)(void *, uint32_t);
            vfs_mount_t mfn = *(const vfs_mount_t *)(p + 4u);
            if (mfn(mount, cache_num) == 0) {
                uint8_t *head = g_ram_0a6c;
                uint8_t *tail;
                *(uintptr_t *)(mount + 8) = p;
                *(const char **)(mount + 4) = path;
                fn_02005860();
                tail = *(uint8_t **)(head + 4);
                *(uint8_t **)(head + 4) = mount + 64;
                *(uint8_t **)(mount + 64) = head;
                *(uint8_t **)(mount + 68) = tail;
                *(uint8_t **)(tail + 0) = mount + 64;
                fn_02005864();
                return mount;
            }
        }
    }

    if (dev != (void *)0)
        fn_01e34e9c(dev);
    fn_01e32b90(mount);
    return (void *)0;
}

int32_t fn_01e346f2(void)
{
    uint8_t *sd = g_ram_3cb0 + 260;
    uint8_t *boot_info = (uint8_t *)(uintptr_t)2048u;
    const uint8_t *ent;

    rom_memset(sd + 8, 0, 20u);
    *(uint32_t *)(sd + 0) = *(const uint32_t *)(boot_info + 16);
    *(uint32_t *)(sd + 4) = *(const uint32_t *)(boot_info + 20);
    *(uint32_t *)(sd + 8) = fn_01e345f2(ro_01e37805);
    *(uint32_t *)(sd + 12) = fn_01e345f2(ro_01e37813);
    *(uint32_t *)(sd + 16) = fn_01e345f2(ro_01e37820);

    ent = (const uint8_t *)(uintptr_t)(*(uint32_t *)(sd + 8)) + 32;
    while (*(const uint16_t *)(ent + 14) == 0u) {
        if (fn_01e34546(ro_01e37824, (const char *)(ent + 16)) == 0) {
            uint32_t tmp = 0u;
            uint32_t cur;
            uint32_t hdr_w[8];
            uint8_t *hdr = (uint8_t *)hdr_w;

            *(uint32_t *)(boot_info + 4) = *(const uint32_t *)(ent + 4);
            *(uint32_t *)(boot_info + 12) = *(const uint32_t *)(ent + 8);
            fn_01e1304a(0u);
            fn_01e01f10(1074025985u, boot_info);
            fn_01e01f10(103u, &tmp);

            cur = *(uint32_t *)(g_ram_3cb0 + 268);
            for (;;) {
                uint32_t len;
                uint32_t end_flag;

                rom_memcpy(hdr, (const void *)(uintptr_t)cur, 32u);
                if (fn_01e01e62(hdr + 2, 30u) != (hdr_w[0] & 0xFFFFu))
                    break;
                len = hdr_w[2];
                end_flag = hdr_w[3] >> 16;
                if (end_flag == 0u) {
                    cur += len;
                    continue;
                }
                {
                    uint32_t align = (boot_info[0] == 1u) ? 256u : 4096u;
                    uint32_t flash_base = *(uint32_t *)(g_ram_3cb0 + 260);
                    uint32_t sfc_base = *(uint32_t *)(g_ram_3cb0 + 264);
                    uint32_t addr = (((flash_base + (cur - sfc_base)) + len + align + 31u)
                                     & (~(align - 1u))) - 16u;
                    fn_01e01e14(g_ram_3cb0 + 148, addr, 16u);
                }
                break;
            }
            fn_01e3464c((const char *)0, ro_01e37827, ro_01e3782b, 0u, (void *)0);
            return 0;
        }
        ent += 32;
    }
    fn_0200587e();
    return -252;
}

void fn_01e34766(void) {}

int32_t fn_01e34806(uint8_t *mount)
{
    uint32_t ext_res = *(uint32_t *)(g_ram_3cb0 + 272);
    uint8_t *p1 = (uint8_t *)fn_01e32b44(40u);
    uint8_t *p0 = mount + 24;
    uint8_t *res_part;

    if (p1 != (uint8_t *)0)
        *(uint8_t **)(p0 + 0) = p1;
    if (ext_res != 0u) {
        uint8_t *p2 = (uint8_t *)fn_01e32b44(40u);
        if (p2 != (uint8_t *)0)
            *(uint8_t **)(p1 + 0) = p2;
        *(uint32_t *)(p1 + 4) = *(uint32_t *)(g_ram_3cb0 + 272);
        rom_memcpy(p1 + 18, ro_01e37813, 16u);
        p1[18u + rom_strlen((const char *)(p1 + 18))] = 0u;
        mount[157] = 3u;
        res_part = p2;
    } else {
        mount[157] = 2u;
        res_part = p1;
    }
    *(uint32_t *)(p0 + 4) = *(uint32_t *)(g_ram_3cb0 + 268);
    p0[18] = (uint8_t)'a';
    p0[19] = (uint8_t)'p';
    p0[20] = (uint8_t)'p';
    p0[21] = 0u;

    *(uint32_t *)(res_part + 4) = *(uint32_t *)(g_ram_3cb0 + 276);
    res_part[18] = (uint8_t)'r';
    res_part[19] = (uint8_t)'e';
    res_part[20] = (uint8_t)'s';
    res_part[21] = 0u;
    return 0;
}

const char *fn_01e3488a(const char *path, char *out)
{
    const char *s = (path[0] == '/') ? (path + 1) : path;
    const char *slash = rom_strchr(s, '/');
    int32_t len = (slash != (const char *)0) ? (int32_t)(slash - s) : (int32_t)rom_strlen(s);
    int32_t n = (len < 15) ? len : 15;
    int32_t i;

    rom_memcpy(out, s, (size_t)n);
    out[n] = '\0';
    for (i = 0; i < n; i++) {
        if ((uint8_t)((uint8_t)out[i] - (uint8_t)'a') <= 25u)
            out[i] = (char)((uint8_t)out[i] - 32u);
    }
    s += len;
    return (s[0] == '/') ? (s + 1) : s;
}

int32_t fn_01e348f6(uint8_t *dir, const char *name, const char *root_name)
{
    uint32_t cur;
    uint32_t from_dir;
    uint32_t hdr_w[8];
    uint8_t *hdr = (uint8_t *)hdr_w;

    if (fn_01e34546(root_name, ro_01e37805) == 0) {
        cur = *(uint32_t *)(g_ram_3cb0 + 268);
    } else if (fn_01e34546(root_name, ro_01e37813) == 0) {
        cur = *(uint32_t *)(g_ram_3cb0 + 272);
    } else if (fn_01e34546(root_name, ro_01e37820) == 0) {
        cur = *(uint32_t *)(g_ram_3cb0 + 276);
    } else {
        return -255;
    }

    if (*(uint32_t *)(dir + 8) != 0u) {
        cur = (*(uint32_t *)(dir + 8) - *(uint32_t *)(g_ram_3cb0 + 260))
            + *(uint32_t *)(g_ram_3cb0 + 264);
        from_dir = 1u;
    } else {
        from_dir = 0u;
    }

    for (;;) {
        rom_memcpy(hdr, (const void *)(uintptr_t)cur, 32u);
        if (fn_01e01e62(hdr + 2, 30u) != (hdr_w[0] & 0xFFFFu))
            return -251;
        if (fn_01e34546((const char *)(hdr + 16), name) == 0) {
            rom_memcpy(dir + 4, hdr, 32u);
            *(uint32_t *)(dir + 8) = (from_dir != 0u) ? cur : hdr_w[1];
            return 0;
        }
        cur += 32u;
        if ((hdr_w[3] >> 16) != 0u)
            return -255;
    }
}

int32_t fn_01e349b2(uint32_t addr, uint8_t *out_hdr, const char *name)
{
    int32_t bad_left = 32;
    uint32_t hdr_w[8];
    uint8_t *hdr = (uint8_t *)hdr_w;

    for (;;) {
        rom_memcpy(hdr, (const void *)(uintptr_t)addr, 32u);
        if (fn_01e01e62(hdr + 2, 30u) != (hdr_w[0] & 0xFFFFu)) {
            bad_left--;
            addr += 32u;
            if (bad_left > 0)
                continue;
            return -254;
        }
        if (fn_01e34546((const char *)(hdr + 16), name) == 0) {
            if (out_hdr != (uint8_t *)0)
                rom_memcpy(out_hdr, hdr, 32u);
            return 0;
        }
        if ((hdr_w[3] >> 16) != 0u)
            return 1;
        addr += 32u;
    }
}

int32_t fn_01e34a1a(uint8_t *file_priv, const uint8_t *dir, const char *name)
{
    int32_t rc = fn_01e349b2(*(const uint32_t *)(dir + 8) + 32u, file_priv + 4, name);

    if (rc == 0) {
        uint32_t addr = *(uint32_t *)(file_priv + 8);
        if ((file_priv[16] & 16u) != 0u) {
            addr = (addr - *(uint32_t *)(g_ram_3cb0 + 260))
                + *(uint32_t *)(g_ram_3cb0 + 264);
        } else {
            addr += *(const uint32_t *)(dir + 8);
        }
        *(uint32_t *)(file_priv + 8) = addr;
    }
    return rc;
}

int32_t fn_01e34a50(uint8_t *file_priv, uint32_t dir_addr, const char *name)
{
    int32_t rc = fn_01e349b2(dir_addr + 32u, file_priv + 4, name);

    if (rc == 0)
        rc = (int32_t)((file_priv[16] >> 1) & 1u) - 1;
    return rc;
}

int32_t fn_01e34a68(uint8_t *out_hdr, const char *name)
{
    uint32_t cur = *(uint32_t *)(g_ram_3cb0 + 276);
    uint32_t hdr_w[8];
    uint8_t *hdr = (uint8_t *)hdr_w;

    for (;;) {
        rom_memcpy(hdr, (const void *)(uintptr_t)cur, 32u);
        if (fn_01e01e62(hdr + 2, 30u) != (hdr_w[0] & 0xFFFFu))
            return -251;
        if (fn_01e34546((const char *)(hdr + 16), name) == 0) {
            rom_memcpy(out_hdr, hdr, 32u);
            *(uint32_t *)(out_hdr + 4) = cur;
            return 0;
        }
        cur += hdr_w[2];
        if ((hdr_w[3] >> 16) != 0u)
            return -255;
    }
}

int32_t fn_01e34ace(uint8_t *fp, const char *path, const char *mode)
{
    uint8_t *priv;
    const char *part_name;
    char comp[17];
    uint32_t dir_w[9];
    uint8_t *dir = (uint8_t *)dir_w;
    int32_t rc = 0;

    (void)mode;
    if (path == (const char *)0)
        return -254;
    priv = (uint8_t *)fn_01e32b3a(36u);
    if (priv == (uint8_t *)0)
        return 0;
    rom_memset(priv, 0, 36u);
    part_name = (const char *)((*(uint8_t **)(fp + 8)) + 18);

    if (rom_strcmp(part_name, ro_01e37832) == 0) {
        rom_memset(comp, 0, 17u);
        rom_memcpy(dir + 4, (const void *)(uintptr_t)(*(uint32_t *)(g_ram_3cb0 + 268)), 32u);
        *(uint32_t *)(dir + 8) = *(uint32_t *)(g_ram_3cb0 + 264);
        path = fn_01e3488a(path, comp);
        if (path[0] == '\0') {
            rc = fn_01e34a1a(priv, dir, comp);
        } else {
            rom_memset(dir, 0, 36u);
            rc = fn_01e348f6(dir, comp, ro_01e37805);
            if (rc == 0) {
                path = fn_01e3488a(path, comp);
                if (path[0] == '\0') {
                    uint32_t da = ((*(uint32_t *)(dir + 8) - 32u)
                                   - *(uint32_t *)(g_ram_3cb0 + 260))
                        + *(uint32_t *)(g_ram_3cb0 + 264);
                    *(uint32_t *)(dir + 8) = da;
                    rc = fn_01e34a50(priv, da, comp);
                } else {
                    rc = fn_01e348f6(dir, comp, ro_01e37805);
                    if (rc == 0) {
                        fn_01e3488a(path, comp);
                        rc = fn_01e34a1a(priv, dir, comp);
                    }
                }
            }
        }
    } else if (rom_strcmp(part_name, ro_01e37820) == 0) {
        rom_memset(comp, 0, 17u);
        path = fn_01e3488a(path, comp);
        if (path[0] == '\0') {
            uint32_t addr;
            rc = fn_01e34a68(priv + 4, comp);
            addr = *(uint32_t *)(priv + 8);
            if (rc == 0) {
                addr += 32u;
                *(uint32_t *)(priv + 8) = addr;
                *(uint32_t *)(priv + 12) -= 32u;
            }
            *(uint32_t *)(g_ram_3cb0 + 72) = addr;
        } else {
            rc = fn_01e34a68(dir + 4, comp);
            if (rc == 0) {
                if ((dir[16] & 15u) != 3u) {
                    rc = -255;
                } else {
                    fn_01e3488a(path, comp);
                    rc = fn_01e34a1a(priv, dir, comp);
                }
            }
        }
    } else if (rom_strcmp(part_name, ro_01e37813) == 0) {
        uint32_t base = *(uint32_t *)(g_ram_3cb0 + 272);
        rom_memset(comp, 0, 17u);
        rom_memcpy(dir + 4, (const void *)(uintptr_t)base, 32u);
        *(uint32_t *)(dir + 8) = base;
        path = fn_01e3488a(path, comp);
        if (path[0] == '\0') {
            rc = fn_01e34a1a(priv, dir, comp);
        } else {
            rom_memset(dir, 0, 36u);
            rc = fn_01e348f6(dir, comp, ro_01e37813);
            if (rc == 0) {
                path = fn_01e3488a(path, comp);
                if (path[0] == '\0') {
                    uint32_t da = ((*(uint32_t *)(dir + 8) - 32u)
                                   - *(uint32_t *)(g_ram_3cb0 + 260))
                        + *(uint32_t *)(g_ram_3cb0 + 264);
                    *(uint32_t *)(dir + 8) = da;
                    rc = fn_01e34a50(priv, da, comp);
                } else {
                    rc = fn_01e348f6(dir, comp, ro_01e37813);
                    if (rc == 0) {
                        fn_01e3488a(path, comp);
                        rc = fn_01e34a1a(priv, dir, comp);
                    }
                }
            }
        }
    } else {
        fn_01e32b90(priv);
        return 0;
    }

    if (rc != 0) {
        fn_01e32b90(priv);
        return rc;
    }
    *(void **)(fp + 12) = priv;
    return 0;
}

uint32_t fn_01e34cb4(uint8_t *fp, void *buf, uint32_t len)
{
    uint8_t *priv;
    uint32_t pos;
    uint32_t addr;
    uint32_t size;
    uint32_t avail;

    if (fp == (uint8_t *)0)
        return 0u;
    priv = *(uint8_t **)(fp + 12);
    if (priv == (uint8_t *)0)
        return 0u;
    pos = *(uint32_t *)(priv + 0);
    addr = *(uint32_t *)(priv + 8);
    size = *(uint32_t *)(priv + 12);
    rom_memcpy(buf, (const void *)(uintptr_t)(addr + pos), len);
    avail = size - pos;
    if (avail < len)
        len = avail;
    *(uint32_t *)(priv + 0) += len;
    return len;
}

int32_t fn_01e34ce4(uint8_t *fp, const uint8_t *buf, uint32_t len)
{
    uint8_t *priv;
    uint32_t pos;
    uint32_t size;
    uint32_t n;
    const uint8_t *sfc_ptr;
    uint32_t i;
    uint32_t flash_addr;

    if (fp == (uint8_t *)0)
        return 0;
    priv = *(uint8_t **)(fp + 12);
    if (priv == (uint8_t *)0)
        return 0;
    pos = *(uint32_t *)(priv + 0);
    size = *(uint32_t *)(priv + 12);
    n = size - pos;
    if (n > len)
        n = len;
    sfc_ptr = (const uint8_t *)(uintptr_t)(*(uint32_t *)(priv + 8) + pos);
    for (i = 0u; i < n; i++) {
        if ((sfc_ptr[i] & buf[i]) != buf[i])
            return -250;
    }
    flash_addr = *(uint32_t *)(g_ram_3cb0 + 260)
        + ((uint32_t)(uintptr_t)sfc_ptr - *(uint32_t *)(g_ram_3cb0 + 264));
    {
        uint32_t written = fn_01e020d0(buf, n, flash_addr);
        if (written != n)
            return (int32_t)written;
    }
    *(uint32_t *)(priv + 0) += n;
    return (int32_t)n;
}

void fn_01e34d42(void) {}

int32_t fn_01e34d86(uint8_t *fp, void *buf, int32_t len)
{
    uint8_t *priv;

    if (fp == (uint8_t *)0)
        return 0;
    priv = *(uint8_t **)(fp + 12);
    if (priv == (uint8_t *)0)
        return 0;
    if (len >= 16)
        len = 16;
    rom_memcpy(buf, priv + 20, (size_t)len);
    return len;
}

int32_t fn_01e34daa(uint8_t *fp)
{
    if (fp != (uint8_t *)0) {
        void *priv = *(void **)(fp + 12);
        if (priv != (void *)0)
            fn_01e32b90(priv);
    }
    return 0;
}

uint32_t fn_01e34dba(uint8_t *fp)
{
    uint8_t *priv = *(uint8_t **)(fp + 12);
    uint8_t cfg;
    uint32_t step;
    uint32_t start;
    uint32_t end;
    uint32_t cmd;

    if (priv == (uint8_t *)0)
        return 0u;
    cfg = g_ram_4b70[365];
    step = ((cfg & 4u) != 0u) ? 256u : 4096u;
    start = (*(uint32_t *)(priv + 8) - *(uint32_t *)(g_ram_3cb0 + 264))
        + *(uint32_t *)(g_ram_3cb0 + 260);
    end = start + *(uint32_t *)(priv + 12);
    if (end > start) {
        cmd = ((uint32_t)(cfg >> 2) & 1u) | 2u;
        while (start < end) {
            if (fn_01e023bc(cmd, start) == 0u)
                return 0u;
            start += step;
        }
    }
    return 1u;
}

void fn_01e34e34(uint8_t *dev)
{
    uint8_t *ops = *(uint8_t **)(dev + 8);
    typedef void (*dev_ioctl_t)(void *, uint32_t, uint32_t);
    dev_ioctl_t fn = *(dev_ioctl_t *)(ops + 24);

    if (fn != (dev_ioctl_t)0)
        fn(dev, 16u, 0u);
}

#endif /* !TK5_HOST_TEST */

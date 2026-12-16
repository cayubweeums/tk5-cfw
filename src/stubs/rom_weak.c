/* WEAK / FAKE ROM stubs — intentional link-smoke only.
 * These are NOT stock. Never flash an image that resolves via these bodies.
 * shortcut: returns zeros / no-ops so a partial q32s link can report undefs
 * for everything else; upgrade when real ROM/.a is available.
 *
 * Cite-only deepening (2026-12-14):
 * - Real declare-only catalog for every symbol below: src/stubs/rom_sdk.h
 *   (q32s-out/local-romsdk-cite-deepen-20261214.md). Bodies in the real device
 *   live in JieLi ROM / closed vendor libs — never invent them here.
 * - Flash vehicle LIVE = stitch+packer-valid → CDN UFW (upgrade29/30), NOT a
 *   smoke ELF (src/link/README.md; q32s-out/matching/link-smoke/BOOT-PATH.md).
 */
#include "rom_sdk.h"

#include <stddef.h>
#include <stdint.h>

/* libc-ish ROM class (memset) — real body in JieLi ROM; fake loop is for
 * link smoke only (rom_sdk.h "libc-ish ROM"; decomp func_0x02106ef0). */
void *func_0x02106ef0(void *dst, int c, size_t n)
{
    unsigned char *p = (unsigned char *)dst;
    size_t i;

    for (i = 0; i < n; i++)
        p[i] = (unsigned char)c;
    return dst;
}

void *func_0x02106ee4(void *dst, const void *src, size_t n) /* memcpy-class fake */
{
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;

    for (i = 0; i < n; i++)
        d[i] = s[i];
    return dst;
}

/* Heap alloc/free-ish ROM entries (rom_sdk.h "heap"); stub zeros so a partial
 * q32s link reports undefs elsewhere instead of resolving fake heap. */
void *FUN_01e32b3a(uint32_t size)
{
    (void)size;
    return 0; /* fake: no heap */
}

uint32_t FUN_01e32b90(void *p)
{
    (void)p;
    return 0;
}

/* NOTE: this stub body is NOT the product TX header path. The real
 * FUN_01e0f07c lives in ROM and serves history_fw.h pump (after
 * FUN_01e044b0(slot)→count), stream_pump_fw.h records, deviceinfo 0xFE fail
 * status, settime ACK 1B; size=86 (rom_sdk.h; q32s-out/all-fns.txt:379).
 * The zero-return here exists only so smoke ELF links. */
uint32_t FUN_01e0f07c(void *hdr, void *payload, uint32_t len)
{
    (void)hdr;
    (void)payload;
    (void)len;
    return 0;
}

/* FatFS / USERLOG seek class — real body in closed vendor lib; the GetDeviceLog
 * reader is product-side (rom_sdk.h "FatFS / USERLOG seek"). */
int FUN_01e343fe(uint32_t handle, uint32_t off, int whence)
{
    (void)handle;
    (void)off;
    (void)whence;
    return -1;
}

int FUN_01e343c0(uint32_t handle, void *buf, uint32_t len)
{
    (void)handle;
    (void)buf;
    (void)len;
    return -1;
}

/* *_stub_missing: declared in rom_sdk.h as ROM/RTOS symbols absent from this
 * tree; empty/-1 fakes keep the smoke link whole (no invented bodies). */
void os_task_create_stub_missing(void) {}
void jl_ble_tx_stub_missing(void) {}
int f_open_stub_missing(void) { return -1; }

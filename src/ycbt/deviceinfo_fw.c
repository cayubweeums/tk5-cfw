/* NON_MATCHING — readable reconstruction of FUN_01e10cea from ForceDecomp +
 * insn-hi2 (0x1e10cea..0x1e10d58). Gate A keeps MATCHING asm bytes.
 *
 * Cite-only deepening (2026-12-14):
 * - LIVE 1.21 immediates @0x1E10D2A/0x1E10D34 (deviceinfo_fw.h); fail TX via FUN_01e0f07c 0xFE.
 * - Flash vehicle = packer-valid CDN UFW, not smoke ELF (BOOT-PATH.md).
 *
 * ABI (from insn / wave35):
 *   - Payload magic must be "GC" at frame[r9+4], frame[r9+5]
 *   - On fail: 1-byte status 0xFE via FUN_01e0f07c
 *   - On ok: 24-byte reply:
 *       [0]=0xa3 [1]=0x00 [2]=0x14 [3]=0x01  → firmware "1.20"
 *       [4]=charge flag (FUN_01e09590 / battery-age gate)
 *       [5]=battery % (FUN_01e075ea)
 *       [6]=*(r4+0x110)^1  [7]=0  [8]=3 … (remaining constants from stock)
 *
 * shortcut: constants 0x14/0x01 are stock 1.20 literals; a rebuild that changes
 *           version must patch these or read from a config symbol.
 * patch sites (MATCHING): VA 0x1E10D2A r1=0x14 (41 71), 0x1E10D34 r1=0x01 (11 70);
 *           q32s mov rN,#imm8 = [((imm&0xf)<<4)|reg, 0x70+(imm>>4)]. See VERSION-BUMP-PREP.md.
 */
#include "deviceinfo_fw.h"

#include <string.h>

/* Host-testable layout builder (same indices as parity/ycbt_deviceinfo_pack). */
int tk5_deviceinfo_build_reply(uint8_t out[24], uint8_t battery_pct,
                               uint8_t charge_flag, uint8_t flag_xor1)
{
    if (out == 0)
        return -1;
    memset(out, 0, 24);
    out[0] = 0xa3;
    out[1] = 0x00;
    out[2] = 0x14; /* fw minor */
    out[3] = 0x01; /* fw major */
    out[4] = charge_flag;
    out[5] = battery_pct;
    out[6] = (uint8_t)(flag_xor1 ^ 1u);
    out[7] = 0;
    out[8] = 3;
    /* stock also writes 1 at offsets matching insn h[sp+0xda] / b[sp+0xde] */
    out[14] = 1;
    out[18] = 1;
    return 24;
}

int tk5_deviceinfo_magic_ok(const uint8_t *payload, unsigned len)
{
    if (payload == 0 || len < 2)
        return 0;
    return payload[0] == TK5_DEVICEINFO_MAGIC0 &&
           payload[1] == TK5_DEVICEINFO_MAGIC1;
}

/* Declare-only: .lst memset + tail format goto outside Gate A invent. */
void tk5_yclib_rev_clear(void *buf, uint32_t fill, uint32_t nbytes);
void tk5_yclib_rev_format(void *buf, const char *a, const char *b, const char *c);

/* Device-side draft of FUN_01e03e8e (Gate A 44) — format yclib_rev into 0x3df0.
 * WAVE75. .lst: clear 32B @0x3DF0; load 3 lit ptrs; tail-goto format.
 * INCLUDE_ASM keep. */
void tk5_yclib_rev_fill(void)
{
    void *buf = (void *)(uintptr_t)0x3DF0u;
    const char *a = (const char *)(uintptr_t)0x1E37962u;
    const char *b = (const char *)(uintptr_t)0x1E37972u;
    const char *c = (const char *)(uintptr_t)0x1E3797Eu;

    tk5_yclib_rev_clear(buf, 0u, 32u);                   /* .lst call memset-class */
    tk5_yclib_rev_format(buf, a, b, c);                  /* .lst tail goto declare-only */
}

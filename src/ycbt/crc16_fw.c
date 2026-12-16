/* NON_MATCHING documentation companion — algorithm lives in parity/ycbt_crc16.c.
 * MATCHING: asm/FUN_01e092f0.s (52 B, was AllFns 16), asm/FUN_01e09324.s (30 B).
 * Stock ABI: FUN_01e092f0(data, len, seed_opt); NULL seed → 0xFFFF.
 * Orbit swap/nibble CRC — NOT IBM/Modbus. Frame len field = payload+6.
 *
 * Cite-only deepening (2026-12-14):
 * - crc16_fw.h Cite-only; Gate B = parity/ycbt_crc16.c; Gate A = INCLUDE_ASM leaves.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 *
 * shortcut: no reimplementation here — INCLUDE_ASM for Gate A, parity for Gate B
 */
#include "crc16_fw.h"

/* Compile-time marker so TU is not empty when linked into host smokes. */
const char tk5_crc16_fw_note[] = "Orbit CRC; MATCHING INCLUDE_ASM; seed NULL=0xFFFF";

/* Device-side NON_MATCHING draft of FUN_01e092f0 (Gate A 52).
 * .lst: NULL seed → 0xFFFF; byte loop rev8/xor/nibble; return r0.l.
 * Host Gate B: parity/ycbt_crc16.c. INCLUDE_ASM keep — do not flip units.json. */
uint16_t tk5_crc16_seeded(const uint8_t *data, int len, const uint16_t *seed_opt)
{
    uint16_t s;
    int i;

    if (seed_opt)
        s = *seed_opt;
    else
        s = 0xFFFFu;

    for (i = 0; i < len; i++) {
        s = (uint16_t)(((s << 8) & 0xFF00u) | ((s >> 8) & 0xFFu));
        s = (uint16_t)(s ^ data[i]);
        s = (uint16_t)(s ^ ((s & 0xFFu) >> 4));
        s = (uint16_t)(s ^ ((s << 12) & 0xFFFFu));
        s = (uint16_t)(s ^ (((s & 0xFFu) << 5) & 0xFFFFu));
    }
    return s;
}

/* Device-side NON_MATCHING draft of FUN_01e09324 (Gate A 30).
 * .lst: push; crc = 092f0(buf, len-2, NULL); store lo @buf+len-2, hi @buf+len-1. */
void tk5_crc16_append(uint8_t *buf, int len)
{
    uint16_t crc;

    if (len < 2)
        return;
    crc = tk5_crc16_seeded(buf, len - 2, 0);
    buf[len - 2] = (uint8_t)(crc & 0xFFu);
    buf[len - 1] = (uint8_t)((crc >> 8) & 0xFFu);
}

/* Device-side NON_MATCHING draft of FUN_01e05700 (Gate A stock_size=38 @0x1E05700
 * AUTHORITATIVE; report identical 38/38). .lst early +0/+4 display odd — trust Gate A
 * bytes; model from +0x8 opcodes. CFG: r4=[sp+68]; r0=[r4+0]; 81 f3 → VA 0x1E32BA0
 * (printf $((0x1E05700+0xc+4+0x2d490)); gap, no units row → declare-only; ≠FUN_01e32b90
 * free-ish @0x1E32B90); clear [r4+0]/[r4+4]/[r4+8]/b[r9+836]/[r4+24]=0; bf f3 →
 * VA 0x1E042BE (printf $((0x1E05700+0x1e+4-5220)); declare-only local — sleep_start cites
 * same VA as tk5_start_post_alloc; no cross-#include); sp+=108; {pc,r12-r4}.
 * Helper bodies/side-effects unmodeled. Soft ABI exposes unaff r9 + spilled obj as args.
 * INCLUDE_ASM keep — do not flip units.json. */
extern void     tk5_crc_call_32ba0(uint32_t v); /* .lst +0xc 81 f3 → 0x1E32BA0 */
extern uint32_t tk5_crc_call_042be(void);       /* .lst +0x1e bf f3 → 0x1E042BE */

uint32_t tk5_crc_obj_clear_05700(uint32_t *obj, uint8_t *ctx_r9)
{
    tk5_crc_call_32ba0(obj[0]);  /* .lst +0xa/+0xc: r0=[r4+0]; call → 0x1E32BA0 */
    obj[0] = 0u;                 /* .lst +0x10/+0x12 [r4+0]=0 */
    obj[1] = 0u;                 /* .lst +0x14 [r4+4]=0 */
    obj[2] = 0u;                 /* .lst +0x16 [r4+8]=0 */
    ctx_r9[836] = 0u;            /* .lst +0x18 b[r9+836] (=+0x344) */
    obj[6] = 0u;                 /* .lst +0x1c [r4+24]=0 */
    return tk5_crc_call_042be(); /* .lst +0x1e → 0x1E042BE; r0 live into epilogue */
}

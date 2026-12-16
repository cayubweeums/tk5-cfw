/* Multi-leaf link smoke — address-of only. Not bootable. Compile -fno-builtin.
 *
 * Cite-only deepening (2026-12-14, deleg frame):
 * - Every extern below is a real MATCHING archive symbol in
 *   q32s-out/matching/libstock_matching.a (1349 objects; combo links with
 *   CRC/DI/setTime/measure/GDL/LED/SLEEP leaves + rom_weak → 0 undef,
 *   src/link/README.md "Proven smoke"). Address-of only — never called here.
 * - rom_weak.c bodies are intentional fakes for link smoke only; an image
 *   resolving through them must not be flashed (src/stubs/rom_weak.c).
 * - rom_sdk.h = declare-only catalog of ROM/vendor symbols (src/stubs/rom_sdk.h).
 * - Not bootable: OTA CFW links no bare-metal ELF needing JieLi ROM _start;
 *   the flash vehicle LIVE is stitch/packer-valid → CDN UFW (upgrade29 dual-pass
 *   E6=0; upgrade30 intentional app.bin 1.21 E6=0) — see
 *   q32s-out/matching/link-smoke/BOOT-PATH.md and src/link/README.md.
 */
#include <stdint.h>

extern uint16_t FUN_01e092f0(uint8_t *data, int len, uint16_t *seed_opt);
extern uint32_t FUN_01e10cea(void);
extern uint32_t FUN_01e10bc2(void);
extern uint32_t FUN_01e0e7c2(uint32_t mtype, uint32_t start_stop);
extern uint32_t FUN_01e113f0(void);
extern uint32_t FUN_01e102f4(void);
extern uint32_t FUN_01e068dc(uint32_t id, uint32_t on);
extern void FUN_01e1179c(void);
extern void FUN_01e0b256(void); /* misc_task opener */
extern void FUN_01e0d570(void); /* bphr_task */
extern void FUN_01e09f3e(void); /* gs_task */
extern void FUN_01e143e8(void); /* misc create crumb */
extern void FUN_01e143f6(void); /* bring-up stub */
extern void FUN_01e1440a(void); /* task-name stub */
extern void FUN_01e1441c(void); /* bring-up cont A */
extern void FUN_01e144a2(void); /* bring-up cont B */
extern void FUN_01e145ac(void); /* bring-up cont C */
extern void FUN_01e017ba(void); /* app_core post */
extern void FUN_01e34224(void); /* task register helper */

uint32_t tk5_link_smoke_combo_n(void)
{
    return 19u;
}

uint32_t tk5_link_smoke_combo_addrs(uint32_t *out, uint32_t cap)
{
    uint32_t n = 19;

    if (out == 0 || cap == 0)
        return n;
    if (cap < n)
        n = cap;
    if (n > 0)
        out[0] = (uint32_t)(uintptr_t)&FUN_01e092f0;
    if (n > 1)
        out[1] = (uint32_t)(uintptr_t)&FUN_01e10cea;
    if (n > 2)
        out[2] = (uint32_t)(uintptr_t)&FUN_01e10bc2;
    if (n > 3)
        out[3] = (uint32_t)(uintptr_t)&FUN_01e0e7c2;
    if (n > 4)
        out[4] = (uint32_t)(uintptr_t)&FUN_01e113f0;
    if (n > 5)
        out[5] = (uint32_t)(uintptr_t)&FUN_01e102f4;
    if (n > 6)
        out[6] = (uint32_t)(uintptr_t)&FUN_01e068dc;
    if (n > 7)
        out[7] = (uint32_t)(uintptr_t)&FUN_01e1179c;
    if (n > 8)
        out[8] = (uint32_t)(uintptr_t)&FUN_01e0b256;
    if (n > 9)
        out[9] = (uint32_t)(uintptr_t)&FUN_01e0d570;
    if (n > 10)
        out[10] = (uint32_t)(uintptr_t)&FUN_01e09f3e;
    if (n > 11)
        out[11] = (uint32_t)(uintptr_t)&FUN_01e143e8;
    if (n > 12)
        out[12] = (uint32_t)(uintptr_t)&FUN_01e143f6;
    if (n > 13)
        out[13] = (uint32_t)(uintptr_t)&FUN_01e1440a;
    if (n > 14)
        out[14] = (uint32_t)(uintptr_t)&FUN_01e1441c;
    if (n > 15)
        out[15] = (uint32_t)(uintptr_t)&FUN_01e144a2;
    if (n > 16)
        out[16] = (uint32_t)(uintptr_t)&FUN_01e145ac;
    if (n > 17)
        out[17] = (uint32_t)(uintptr_t)&FUN_01e017ba;
    if (n > 18)
        out[18] = (uint32_t)(uintptr_t)&FUN_01e34224;
    return n;
}

/* NON_MATCHING — readable C draft of FUN_01e04336 (FatFS magic writer).
 *
 * Gate B note: documentation-grade ONLY. Stock-identical owner remains
 * asm/FUN_01e04336.s (kind=asm, note=INCLUDE_ASM; units.json stock_size=72
 * @0x1E04336; report.json matched_bytes=72/72, identical=true, sha a9def3b9…4e2).
 * Do NOT flip units.json. tk5_-prefixed symbols so this draft can never collide
 * with the MATCHING FUN symbol at link time. Poison 0x1e22a78–0x1e23b2e untouched.
 * Full ABI/CFG notes: q32s-out/phase1-fun01e04336-promote-20261214.md.
 */
#include <stdint.h>

/* Opaque stock helpers referenced by the asm unit (declare-only, no invented
 * bodies). Relative-call targets in the .lst may resolve to ROM/FatFS helpers. */
extern uint32_t tk5_magic_gate_check(void); /* fail-check call @.lst 0x4 */
extern void *tk5_memset_record(void *dst, int c, uint32_t n); /* memset-class @.lst 0x1a */
extern uint32_t tk5_fatfs_magic_pack_store(uint32_t v); /* pack call @.lst 0x2e */
extern uint32_t tk5_fatfs_magic_write_a(uint32_t *slot); /* write calls @.lst 0x36/0x40 */

/* uRam slot for the FatFS magic record (SLEEP-EVT-HANDLERS.md l.39;
 * FATFS-PARTITION-FINDINGS.md: uRam00003a10). Stock uses it as a bare address. */
#define TK5_RAM_FATFS_MAGIC_SLOT 0x3A10u

/* Readable skeleton of the magic writer. Semantics per Frame's FUN_01e04336.lst
 * ONLY; deliberately minimal — no invented accumulator names or tail bytes. */
void tk5_fatfs_magic_write(void)
{
    if (tk5_magic_gate_check() == 0u) {   /* .lst 0x4/0x6: guard → skip to epilogue */
        return;
    }

    *(volatile uint16_t *)(uintptr_t)(0x253Cu + 880u) = 0u; /* .lst 0x8–0x10: clear h[..+880] */

    uint32_t record[3];                   /* .lst 0x2/0x14: sp += -12 → 12-byte stack buffer */
    tk5_memset_record(record, 0, 12u);    /* .lst 0x16–0x1a: memset-class, n=12 */

    record[0] = 0x55AA1234u;              /* .lst 0x1e–0x2c: FatFS magic literal → buffer */
    tk5_fatfs_magic_pack_store(record[0]);/* .lst 0x2e: pack call */

    uint32_t *slot = (uint32_t *)(uintptr_t)TK5_RAM_FATFS_MAGIC_SLOT; /* .lst 0x1e: r5=0x3A10 */
    tk5_fatfs_magic_write_a(slot);        /* .lst 0x36/0x40: write 12 B to [r5] */
}

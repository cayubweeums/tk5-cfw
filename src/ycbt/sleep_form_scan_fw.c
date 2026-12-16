/* NON_MATCHING — readable C draft of FUN_01e04db2 (sleep form scanner).
 *
 * Gate B note: this TU is documentation-grade ONLY. The stock-identical owner remains
 * asm/FUN_01e04db2.s (kind=asm, note=INCLUDE_ASM, report.json matched_bytes=512/512,
 * identical=true, sha 416cc4c2...ae11). Do NOT flip units.json kind until matching_report
 * proves byte identity (PROMOTE.md rule). Symbols are tk5_-prefixed so this draft can never
 * collide with the MATCHING FUN symbol at link time.
 *
 * CFG source: q32s-out/matching/disasm/FUN_01e04db2.lst (Frame, stock_vma=0x1E04DB2)
 * + existing ForceDecomp q32s-out/wave52-force.txt lines 184-323. Full ABI/CFG notes:
 * q32s-out/phase1-fun01e04db2-promote-20261214.md. Poison window 0x1e22a78-0x1e23b2e
 * stays bytes-only (no ForceDecomp); this scanner never touches gs_sleep_fsm.
 */
#include <stdint.h>
#include "sleep_form_fw.h"

#define TK5_SCAN_MAX          0x155u /* sleep_form_fw.h TK5_SLEEP_FORM_MAX */
#define TK5_MISS_BREAK        4u     /* decomp: break when miss counter > 3 */
#define TK5_SEGS_CAP          50u    /* decomp: if (seg_count >= 50) tail path */
#define TK5_WINDOW_THRESH     0xE1u  /* decomp: (now - total) >> 4 < 0xE1 */

/* Opaque stock helpers referenced by the asm unit (declare-only, no invented bodies). */
extern int tk5_form_guard_a(void);   /* .lst off 0x6  — return-0 guard */
extern int tk5_form_guard_b(void);   /* .lst off 0xc  — return-0 guard */
extern void tk5_form_seek_read12(uint32_t rec_off, uint8_t *out12); /* .lst 0xcc/0xd8 pair */
extern uint8_t *tk5_seg_bank(void);  /* pcRam00002850 per decomp */
extern void tk5_evt_dispatch(uint32_t mode, uint32_t now); /* FUN_01e04fb2 tail */

/* Readable skeleton of the scan loop (off 0xcc-0x1aa in .lst). Semantics per
 * wave52-force.txt: magic-gated 12B records, F1-F4 tag gate, bounds-checked
 * 8B segment append, per-tag duration accumulators. */
uint32_t tk5_sleep_form_scan(uint32_t now)
{
    uint32_t rec_off = 0;      /* r4: record stride cursor (+= 12) */
    uint32_t misses = 0;       /* r7: consecutive-magic-miss counter */
    uint8_t rec[TK5_SLEEP_FORM_SIZE];

    if (tk5_form_guard_a() == 0) return 0u;   /* off 0xa: f8 20 */
    if (tk5_form_guard_b() == 0) return 0u;   /* off 0x10: f5 20 */

    for (uint32_t i = 0; i < TK5_SCAN_MAX; i++) {
        tk5_form_seek_read12(rec_off, rec);   /* off 0xcc-0xe0 */
        uint32_t magic = (uint32_t)rec[0] | ((uint32_t)rec[1] << 8)
                       | ((uint32_t)rec[2] << 16) | ((uint32_t)rec[3] << 24);
        if (magic != TK5_SLEEP_FORM_MAGIC) {          /* r14 literal */
            if (++misses >= TK5_MISS_BREAK) break;    /* off 0x186-0x188 */
            rec_off += TK5_SLEEP_FORM_SIZE;           /* off 0x18c: r4 += 12 */
            continue;
        }
        misses = 0;                                    /* off 0xfc */
        uint8_t tag = rec[4];                          /* b[sp+56] */
        if ((uint8_t)(tag + 0xFu) >= 5u) {             /* F1-F4 gate, Nap 0xF5 excluded */
            rec_off += TK5_SLEEP_FORM_SIZE;
            continue;
        }
        /* bounds check + 8B segment append + per-tag accumulate:
         * see .lst off 0x102-0x17e and wave52 decomp lines 267-292. Intentionally
         * left as a documented gap in this draft — do not invent accumulator names. */
        (void)tk5_seg_bank();
        rec_off += TK5_SLEEP_FORM_SIZE;
    }

    /* tail: window select + evt JT dispatch (.lst off 0x1b0-0x1f6, decomp 300-318) */
    tk5_evt_dispatch(1u, now); /* mode branch (param_1 - total) >> 4 < 0xE1 simplified; see note */
    return now;
}

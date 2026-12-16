/* FatFS mount paths from app.bin (NON_MATCHING). Gate B: parity/ycbt_fatfs_paths.*
 *
 * Cite-only deepening (2026-12-14):
 * - history_slot maps to FUN_01e044b0(slot) used by history_fw openers (SPORT/
 *   HEART/BLOOD/ALL/BODY). USERLOG journal is a separate FatFS file (userlog_fw
 *   64 B records) — not a history_slot stream.
 * - Never send history-delete 0x054x unless user opts in (frame_fw.h).
 * - Paths are string-table docs for Gate B host; not a flash vehicle.
 */
#ifndef TK5_YCBT_FATFS_FW_H
#define TK5_YCBT_FATFS_FW_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    const char *path;
    int history_slot; /* FUN_01e044b0 slot, or -1 */
} tk5_fatfs_path_t;

extern const tk5_fatfs_path_t TK5_FATFS_PATHS[];
extern const size_t TK5_FATFS_PATH_COUNT;

const tk5_fatfs_path_t *tk5_fatfs_lookup(const char *name);

/* Device-side NON_MATCHING drafts around FUN_01e044b0 (slot demux). */
int tk5_fatfs_history_slot_ok(int slot);
const tk5_fatfs_path_t *tk5_fatfs_history_by_slot(int slot);

/* Device-side NON_MATCHING draft of FUN_01e04474 (CRC32, Gate A 60). */
uint32_t tk5_fatfs_crc32(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr);
/* Device-side NON_MATCHING draft of FUN_01e04446 (locked xfer, Gate A 46). */
uint32_t tk5_fatfs_locked_xfer(uint32_t a0, uint32_t a1, uint32_t a2);
/* Device-side NON_MATCHING draft of FUN_01e04164 (locked op, Gate A 40). */
uint32_t tk5_fatfs_locked_op(uint32_t a0, uint32_t a1, uint32_t a2);
/* Device-side NON_MATCHING draft of FUN_01e023bc (flash mark bank, Gate A 40). */
uint32_t tk5_fatfs_flash_mark_apply(uint32_t dest, uint32_t mask);
uint32_t tk5_fatfs_flash_mark_bank(uint32_t bank, uint32_t mask);
/* Device-side NON_MATCHING draft of FUN_01e024f2 (mode→mask, Gate A 40). */
uint32_t tk5_fatfs_mode_mask_apply(uint32_t unused_r0, uint32_t mask);
uint32_t tk5_fatfs_mode_mask_from_state(void);
/* Device-side NON_MATCHING draft of FUN_01e2a9d2 (Gate A 44) — copy until NUL then zero-pad.
 * Gate A stock_size=44 AUTHORITATIVE; fully inline; INCLUDE_ASM keep. */
void tk5_fatfs_strncpy_zeropad(uint8_t *dst, const uint8_t *src, uint32_t n);
/* Device-side NON_MATCHING draft of FUN_01e2b396 (Gate A 44) — clz normalize leaf.
 * Gate A stock_size=44 AUTHORITATIVE; helper @ VA 0x1E2AE56 declare-only (no units.json
 * row); INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_fatfs_clz_normalize(uint32_t *obj);
/* Device-side NON_MATCHING draft of FUN_01e2b8fa (Gate A 44) — sibling clz normalize.
 * Same helper VA 0x1E2AE56 (declare-only); INCLUDE_ASM keep. */
uint32_t tk5_fatfs_clz_normalize_b(uint32_t *obj);
/* Device-side NON_MATCHING draft of FUN_01e2bd58 (Gate A 44) — u32→IEEE-ish hi leaf;
 * returns the (r0,r1) pair via out-params. Helper VA 0x1E2AE76 = FUN_01e2ae76
 * (declare-only; next-insn PC-relative call target, not base+rel); INCLUDE_ASM keep. */
void tk5_fatfs_u32_to_ieee_hi(uint32_t v, uint32_t *lo_out, uint32_t *hi_out);
void tk5_fatfs_i32_to_ieee64(int32_t v, uint32_t *lo_out, uint32_t *hi_out); /* FUN_01e2b5c8 draft (Gate A 58) */
/* Device-side NON_MATCHING draft of FUN_01e2c5fe (Gate A 44) — slot table walk @0x22A8.
 * ROM compare helper declare-only; INCLUDE_ASM keep. */
void *tk5_fatfs_slot_find_flag(const void *key);
/* Device-side NON_MATCHING draft of FUN_01e2c00e (Gate A 46) — loop find by half
 * key via deepened `tk5_fatfs_half_probe` @0x1E2BFD2; helper @0x1E2BFEE now deepened in place too.
 * Base literal 0x1FC0; INCLUDE_ASM keep. */
void *tk5_fatfs_slot_find_by_half(uint32_t half_key);
/* Device-side NON_MATCHING draft of FUN_01e2ec64 (Gate A 46) — half-find then fill
 * or zero-pad 6B. Calls 2c00e; deepened `tk5_fatfs_half_copy_into` @0x1E2EA54;
 * helpers @0x1E41A8A/ROM @0x2106EF0 declare-only. */
void tk5_fatfs_half_find_fill6(uint32_t half_key, uint8_t *flag_out, void *dst6);
/* Device-side NON_MATCHING draft of FUN_01e2c5d6 (Gate A stock_size=40 AUTHORITATIVE) —
 * walk 24×4B entries from head lit @0x2350; if (h[entry+2]>>4)==nibble clear both halves.
 * Fully inline; INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_slot_clear_by_nibble(uint32_t nibble);
/* Device-side NON_MATCHING draft of FUN_01e2ca72 (Gate A stock_size=42 AUTHORITATIVE) —
 * map mode {2→2,4→0,6→1} into b[0x2208 + code*8 + 4]=1 then call helper;
 * other modes skip store/call. Helper declare-only → VA 0x1E2CA0E.
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_mode_tail(void); /* .lst call → VA 0x1E2CA0E = FUN_01e2ca0e size 100 */
void tk5_fatfs_mode_flag_set(uint32_t mode);
/* Device-side NON_MATCHING draft of FUN_01e2b662 (Gate A stock_size=40 AUTHORITATIVE) —
 * 64-bit-ish right shift of (hi:lo) by sh bits; fully inline (no outside helpers).
 * Returns new lo; writes new hi via *hi_out. INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_u64_shr(uint32_t lo, uint32_t hi, uint32_t sh, uint32_t *hi_out);
/* Device-side NON_MATCHING draft of FUN_01e2acd4 (Gate A stock_size=40 AUTHORITATIVE) —
 * renormalize obj pair via helpers then store; return 12-norm.
 * Helper @0x1E2ACFC + @0x1E2AE76 deepened. INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_pair_norm16(uint32_t a, uint32_t b); /* .lst call → VA 0x1E2ACFC; body deepened in fatfs_fw.c (zero external helpers, fully inline dual-rts) */
void tk5_fatfs_pair_ieee76(uint32_t a, uint32_t b, uint32_t count, uint32_t *lo_out, uint32_t *hi_out); /* FUN_01e2ae76 Gate A 38; arity a/b/count; outs model live r0/r1 */
uint32_t tk5_fatfs_obj_renorm12(uint32_t *obj);
/* Device-side NON_MATCHING draft of FUN_01e2ff84 (Gate A stock_size=42 AUTHORITATIVE) —
 * arm slot object via *[0x1104]; fill fields; tail code 131.
 * Prep leaf @VA 0x1E2FF6A (size 26) DEEPENED in fatfs_fw.c 2026-12-15 (NON_MATCHING soft body;
 * helper @VA 0x1E2E50C declare-only — c0 f3 trampoline, outside this leaf's Gate A).
 * Tail helper VA 0x1E2EAB4 (size 60) remains declare-only.
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_slot_arm_prep(void); /* .lst call → VA 0x1E2FF6A; body deepened in fatfs_fw.c (NON_MATCHING soft; helper e50c stays declare-only) */
void tk5_fatfs_slot_arm_tail(uint32_t *slot, uint32_t code); /* .lst goto → VA 0x1E2EAB4 */
void tk5_fatfs_slot_arm_131(uint32_t arg);
/* Device-side NON_MATCHING draft of FUN_01e2ea2a (Gate A stock_size=42 AUTHORITATIVE) —
 * gated xfer via buffer @0x1FD0 then tail.
 * Gate `tk5_fatfs_xfer_gate_d0e8` DEEPENED in fatfs_fw.c 2026-12-15 (single definition; the two
 * duplicate externs collapsed — soft body mirrors .lst, helper @VA 0x1E2D0D6 declare-only).
 * Helpers declare-only: mid → VA 0x1E2D10A (deepened in fatfs_fw.c) / ROM 0x2106EE4 /
 * 0x1E2E9DC (78). INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_xfer_gate_d0e8(void); /* .lst call → VA 0x1E2D0E8 (stock_size=34 AUTHORITATIVE); body deepened in fatfs_fw.c 2026-12-15 (NON_MATCHING, soft-only) */
void tk5_fatfs_xfer_mid_d10a(void); /* .lst call → VA 0x1E2D10A */
void tk5_fatfs_rom_copy(void *dst, const void *src, uint32_t n); /* .lst → VA 0x2106EE4 ROM */
uint32_t tk5_fatfs_xfer_tail_e9dc(uint32_t a0, uint32_t a1, uint32_t a2); /* .lst → VA 0x1E2E9DC Gate A 78 ABSORB; REUSE d0d6/c5c6/d1c8 */
void tk5_fatfs_xfer_via_1fd0(uint32_t a, uint32_t b, uint32_t c);
/* Device-side NON_MATCHING draft of FUN_01e2d21a (Gate A stock_size=52 AUTHORITATIVE) —
 * gated xfer-pack leaf; sibling of tk5_fatfs_xfer_via_1fd0.
 * Helpers declare-only/reuse (outside Gate A): gate → VA 0x1E2D0E8 (34, reuse),
 * mid → VA 0x1E2D10A (22, reuse), pack-helper → VA 0x1E2CFC2 (FUN_01e2cfc2 size 188),
 * tail → VA 0x1E2D1C8 (FUN_01e2d1c8 size 82). Lits: dest 0x1FC8, n=5, b0(c) at [sp].
 * INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_xfer_cfc2(uint32_t lit_dest, uint32_t a, uint32_t n, uint32_t b); /* .lst +0x28 call → VA 0x1E2CFC2; declare-only; arity uint32_t — stock leaves r0 live into the d1c8 tail-call */
/* Device-side NON_MATCHING draft of FUN_01e2d1c8 (Gate A stock_size=82 AUTHORITATIVE) — deepened
 * in fatfs_fw.c 2026-12-15 (soft-only; single definition, no second alias). Arity re-derived from
 * .lst: r5=r0 saves live-in at entry, epilogue r0=r4 → uint32_t(uint32_t); caller passes cfc2's
 * return. Helpers: +0x22 declare-only tk5_fatfs_xfer_helper_d0d6 (VA 0x1E2D0D6, do NOT deepen);
 * +0x2a REUSE tk5_fatfs_slot_find_by_half (VA 0x1E2C00E); +0x3a declare-only
 * tk5_fatfs_xfer_helper_d120 (VA 0x1E2D120, size 168, do NOT deepen). INCLUDE_ASM keep; units.json
 * kind untouched. */
uint32_t tk5_fatfs_xfer_d1c8(uint32_t arg); /* .lst +0x2a tail-call → VA 0x1E2D1C8; body deepened in fatfs_fw.c (NON_MATCHING soft) */
void tk5_fatfs_xfer_pack_1fc8(uint32_t a, uint32_t b, uint32_t c);
/* Device-side NON_MATCHING draft of FUN_01e2f7c2 (Gate A stock_size=48 AUTHORITATIVE) —
 * fill slot object via *[0x246c] with 6+16 byte ROM copies when tag==255.
 * Helper declare-only: ROM VA 0x2106EE4 (reuse tk5_fatfs_rom_copy).
 * INCLUDE_ASM keep; do not flip units.json. */
int32_t tk5_fatfs_slot_fill6_16(uint32_t key, const void *src6, const void *src16);
/* Device-side NON_MATCHING draft of FUN_01e2c308 (Gate A stock_size=48 AUTHORITATIVE) —
 * OR (nibble&15)|160 into flag byte at base+180 (@0x23B4), prep, ROM-wait until 0, cleanup.
 * Helpers declare-only: VA 0x1E2C2DC (16) / ROM 0x2106DB8 / 0x1E2C2FE (10).
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_flag_prep_c2dc(void); /* .lst call → VA 0x1E2C2DC */
void tk5_fatfs_rom_yield1(uint32_t one); /* .lst call → VA 0x2106DB8 ROM */
void tk5_fatfs_flag_tail_c2fe(uint32_t *base); /* .lst call → VA 0x1E2C2FE */
void tk5_fatfs_flag_or160_wait(uint32_t nibble);
/* Device-side NON_MATCHING draft of FUN_01e2c7a8 (Gate A stock_size=50 AUTHORITATIVE) —
 * build stack pkt (half=16; optional 6B ROM copy from src6 into +9) then tail.
 * Helpers declare-only: ROM VA 0x2106EE4 (reuse tk5_fatfs_rom_copy) / VA 0x1E33CC6 (170).
 * INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_pkt16_tail_33cc6(void *pkt); /* .lst call → VA 0x1E33CC6 */
uint32_t tk5_fatfs_pkt16_build_call(uint32_t src6, uint32_t w4, uint32_t b8, uint32_t w16);
/* Device-side NON_MATCHING draft of FUN_01e2fb9c (Gate A stock_size=50 AUTHORITATIVE) —
 * arm *[0x1104] (+368=1,+372=tag), pack a/b into stack bufs, tail.
 * Helpers declare-only: VA 0x1E2E9AA (18) / VA 0x1E41EC2 (294).
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_obj_pack_e9aa(void *obj, void *buf); /* .lst → VA 0x1E2E9AA; body deepened in fatfs_fw.c 2026-12-14/15 (16-byte obj pack leaf, zero helpers, fully inline closed CFG) */
uint32_t tk5_fatfs_dual_tail_41ec2(const void *buf_a, const void *buf_b); /* .lst → VA 0x1E41EC2; arity 1→2 (r0/r1 unsaved); body deepened 2026-12-15 */
uint32_t tk5_fatfs_head1104_dual_pack(void *a, void *b, uint32_t tag);
/* Device-side NON_MATCHING draft of FUN_01e2fc0a (Gate A stock_size=50 AUTHORITATIVE) —
 * build pkt (b0=a,b1=14), half-fill, store c, pack d, tail(pkt,16).
 * Helpers declare-only: VA 0x1E2C5C6 (16) / 0x1E2FBCE (60); pack deepened in fatfs_fw.c.
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_fatfs_half_fill_c5c6(void *pkt, uint32_t n, uint32_t arg); /* .lst → VA 0x1E2C5C6; body deepened in fatfs_fw.c 2026-12-14/15 (half-word LE store leaf, zero helpers, fully inline closed CFG) */
void tk5_fatfs_obj_pack_e9bc(void *obj, void *buf); /* .lst → VA 0x1E2E9BC; body deepened in fatfs_fw.c 2026-12-14/15 (6-byte obj pack leaf, zero helpers, fully inline closed CFG) */
uint32_t tk5_fatfs_pkt_tail_fbce(void *pkt, uint32_t n); /* .lst → VA 0x1E2FBCE */
uint32_t tk5_fatfs_pkt14_build_call(uint8_t a, uint32_t b, uint8_t c, void *d);
/* Device-side NON_MATCHING draft of FUN_01e2ffd0 (Gate A stock_size=58 AUTHORITATIVE) —
 * sibling of tk5_fatfs_pkt14_build_call: same 16B stack-pkt spine PLUS an extra middle
 * helper call before tail(pkt,16). Helpers: REUSE declare-only VA 0x1E2C5C6 (16) /
 * 0x1E2E9BC (18) / 0x1E2FBCE (60); NEW declare-only tk5_fatfs_call_2c590 → VA 0x1E2C590
 * (units.json FUN_01e2c590 stock_size=38; next-insn rule printf-verified). r2 for the
 * middle call is .lst +0x28 `72 02` = [sp+28] caller-stack slot — pass-through param.
 * INCLUDE_ASM keep; do not flip units.json. */
extern uint32_t tk5_fatfs_call_2c590(void *pkt, uint32_t n, uint32_t stk_r2); /* .lst +0x2e call → VA 0x1E2C590; body deepened in fatfs_fw.c 2026-12-14/15 (u32 LE store leaf, zero helpers) */
uint32_t tk5_fatfs_pkt_sp_fill14(uint8_t a, uint32_t b, uint8_t c, void *d, uint32_t stk_r2);
/* Device-side NON_MATCHING draft of FUN_01e2fd74 (Gate A stock_size=60 AUTHORITATIVE) —
 * third sibling of the pkt spine; pkt head is literal halfword 0x0EDE (not arg bytes) and
 * the middle call's r2 is orig r3 (4th param c), NOT [sp+28] pass-through. Helpers ALL REUSE:
 * VA 0x1E2C5C6 (16) / 0x1E2E9BC (18) / declare-only tk5_fatfs_call_2c590 @0x1E2C590 (38,
 * declared by fill14 — no second alias) / 0x1E2FBCE (60). INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_pkt_sp_fill_ede(uint32_t a, uint8_t b, void *obj, uint32_t c);
/* Device-side NON_MATCHING draft of FUN_01e2c03c (Gate A stock_size=52 AUTHORITATIVE) —
 * walk 24 entries from head @0x2350; match nibble+half; return low nibble or 0.
 * Fully inline; INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_slot_nibble_half_match(uint32_t nibble, uint32_t half_lo);
/* Device-side NON_MATCHING draft of FUN_01e2c6f6 (Gate A stock_size=52 AUTHORITATIVE) —
 * head lit @0x2350; +96B base; walk 8 halfwords at byte stride +4; if (h>>6)!=0 → reuse
 * tk5_fatfs_slot_find_by_half(hi6) @ VA 0x1E2C00E (Gate A 46, next-insn rule); null→1;
 * else return (b[handle+1238]==0)?1:0; no match in 8 → 1. Fully inline except callee reuse.
 * INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_slot_hi6_probe(void);
/* Device-side NON_MATCHING draft of FUN_01e2a99e (Gate A stock_size=52 AUTHORITATIVE) — fatfs
 * 64-bit slot-bump leaf: head=*[0xC90]; slot=head+164; call with magics 0x4C957F2D/0x5851F42D →
 * VA 0x1E2B948 (next-insn rule: call_site+4+tag; no units row → declare-only); store hi'=hi+0+c,
 * lo'=ret−(−1); return masked hi'&0x7FFFFFFF. INCLUDE_ASM keep; do not flip units.json. */
extern uint32_t tk5_fatfs_call_b948(uint32_t lo, uint32_t hi, uint32_t magic_a, uint32_t magic_b); /* .lst +0x1e call → VA 0x1E2B948 (declare-only) */
uint32_t tk5_fatfs_slot_c90_bump64(void);

/* Device-side NON_MATCHING draft of FUN_01e2b926 (Gate A stock_size=54 AUTHORITATIVE) —
 * fully inline cross-mul pack (no calls). Returns packed mid in r0. INCLUDE_ASM keep. */
uint32_t tk5_fatfs_cross_mul_pack(uint32_t a, uint32_t b, uint32_t c, uint32_t d);

/* Device-side NON_MATCHING draft of FUN_01e2bd22 (Gate A stock_size=54 AUTHORITATIVE) —
 * IEEE float→u32 extract leaf; fully inline (no helpers/calls). Sign<0 → 0; exp<127 → 0;
 * e=exp−127>31 → −1; else mant=(a0&0x7FFFFF)|0x800000 then <<(exp−150) if e>22 else >> (150−exp).
 * INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_fatfs_ieee_to_u32(uint32_t bits);

/* Device-side NON_MATCHING draft of FUN_01e2b032 (Gate A stock_size=58 AUTHORITATIVE) —
 * IEEE float bit-pattern compare leaf (−1/0/1). Fully inline (no helpers/calls).
 * NaN/Inf abs > 0x7F800000 → −1; both ±0 → 0. INCLUDE_ASM keep. */
int32_t tk5_fatfs_ieee_cmp(uint32_t a, uint32_t b);

/* Device-side NON_MATCHING draft of FUN_01e2caf6 (Gate A stock_size=58 AUTHORITATIVE) —
 * nibble mode probe leaf: nibble=b[0x10F6+1]&15; nibble<=lim → 0; else r=tk5_fatfs_call_353b8(
 * lim+118, slot, 59); r!=59 → 0; else (b[slot+38]&0xF0)==0xA0 ? 1 : 0. Helper declare-only →
 * VA 0x1E353B8 = FUN_01e353b8 stock_size=202 (next-insn rule: call_site+4+tag, printf-verified;
 * outside Gate A of this leaf). INCLUDE_ASM keep; units.json kind not flipped. */
extern uint32_t tk5_fatfs_call_353b8(uint32_t idx, uint32_t *slot, uint32_t magic59); /* .lst +0x1e call → VA 0x1E353B8 (declare-only) */
uint32_t tk5_fatfs_nibble_mode_probe(uint32_t *slot, uint32_t lim);

/* Device-side NON_MATCHING draft of FUN_01e2c9a6 (Gate A stock_size=74 AUTHORITATIVE) —
 * slot-list walk leaf; arity 1 (r0 sole live-in per .lst prologue save set); zero helpers,
 * fully inline closed CFG. Deepened NEW in fatfs_fw.c 2026-12-15; INCLUDE_ASM keep;
 * units.json kind not flipped. Closes the d0d6 goto-tail chain (stock side). */
uint32_t tk5_fatfs_slot_walk_c9a6(uint32_t arg);

/* Device-side NON_MATCHING draft of FUN_01e2fafc (Gate A stock_size=28 AUTHORITATIVE) —
 * head RMW leaf; arity 1 (r0 sole live-in; NO prologue saves per .lst); zero calls, fully
 * inline. Returns reconstructed r0 (live at rts). Deepened NEW in fatfs_fw.c 2026-12-15;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_fatfs_head1104_half_rmw(uint32_t bit14_src);

/* Device-side NON_MATCHING draft of FUN_01e2faea (Gate A stock_size=18 AUTHORITATIVE) —
 * head byte-pair store leaf; arity 2 (r0/r1 both live-in; NO prologue saves per .lst;
 * regs untouched at rts ⇒ void). Zero calls, fully inline. Deepened NEW in fatfs_fw.c
 * 2026-12-15; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_head1104_byte_pair_faea(uint32_t lo_r0, uint32_t hi_r1);

/* Device-side NON_MATCHING draft of FUN_01e2fad6 (Gate A stock_size=20 AUTHORITATIVE) —
 * head bit-clear byte-pair store leaf; arity 1 (r0 live-in masked at +0x8; NO prologue
 * saves per .lst; regs untouched at rts ⇒ void). Zero calls, fully inline. Deepened NEW
 * in fatfs_fw.c 2026-12-15; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_head1104_byte_clear_fad6(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e2cae2 (Gate A stock_size=20 AUTHORITATIVE) —
 * flag mask-and-writeback leaf; arity void(void) (no live-in args per .lst — absolute base
 * 0x23B4, byte at +181 masked &=0xF8, written back). Zero calls, fully inline. Deepened NEW
 * in fatfs_fw.c 2026-12-15; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_flag_and_cae2(void);

/* Device-side NON_MATCHING draft of FUN_01e2a98a (Gate A stock_size=20 AUTHORITATIVE) —
 * head clear+store leaf; arity void(uint32_t v) (r0 live-in stored at +0xe; NO prologue
 * saves per .lst; regs untouched at rts ⇒ void). Zero calls, fully inline. Both stores are
 * WORD stores ([] opcode) at byte offsets 168/164 of head=*[0xC90]. Deepened NEW in
 * fatfs_fw.c 2026-12-15; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_c90_store_a98a(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e2e99a (Gate A stock_size=16 AUTHORITATIVE) —
 * big-endian byte-pair store leaf; arity void(uint8_t *base, uint32_t idx, uint32_t v):
 * r0/r1/r2 ALL live-in per .lst (no prologue saves; none written before first use); zero
 * calls, fully inline. Stores hi then lo of v at base[idx], base[idx+1]. Deepened NEW in
 * fatfs_fw.c 2026-12-15; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_be_store16_e99a(uint8_t *base, uint32_t idx, uint32_t v);

#ifdef __cplusplus
}
#endif

#endif

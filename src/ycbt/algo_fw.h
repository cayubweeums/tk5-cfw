/* Sleep/sport algo descriptor @ 0x1e38640 + registry bits (NON_MATCHING).
 * Gate B: parity/ycbt_algo_desc.* + ycbt_algo_registry.*
 * +0x00 methods_va points at 0x1e38668 (data, never ForceDecomp).
 *
 * Cite-only deepening (2026-12-14):
 * - methods_va @0x1e38668 is DATA — never ForceDecomp as code.
 * - EVT_SLEEP/STEPS feed sleep_form / history SPORT buckets; probe class 9
 *   from i2c_fw before bring-up. Measure +0x104 CLOSED (stock NULL @0x4504).
 * - Poison sleep FSM 0x1e22a78–0x1e23b2e stays InsnWindow — do not reopen.
 */
#ifndef TK5_YCBT_ALGO_FW_H
#define TK5_YCBT_ALGO_FW_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_ALGO_DESC_BYTES       0x50u
#define TK5_ALGO_DESC_VA          0x01e38640u
#define TK5_ALGO_METHODS_VA       0x01e38668u
#define TK5_ALGO_DESC_FN_EVT      0x01e093f2u
#define TK5_ALGO_DESC_FN_0X28     0x01e092c4u
#define TK5_ALGO_DESC_FN_0X2C     0x01e095d2u
#define TK5_ALGO_DESC_FN_0X30     0x01e09626u
#define TK5_ALGO_DESC_FN_0X34     0x01e092dcu
#define TK5_ALGO_DESC_FN_0X38     0x01e092e0u
#define TK5_ALGO_DESC_FN_TICK     0x01e04076u

#define TK5_ALGO_EVT_STEPS        7u
#define TK5_ALGO_EVT_SLEEP        8u
#define TK5_ALGO_EVT_BLE_FRAME    0x12u
#define TK5_ALGO_EVT_ACT_STATE    0x14u
#define TK5_ALGO_EVT_IMU_ID       0x1eu

#define TK5_ALGO_MASK_SLEEP       0x2u
#define TK5_ALGO_MASK_BLE         0x400u
#define TK5_ALGO_MASK_OPEN        0x3u
#define TK5_ALGO_SLOT_MAX         16u

typedef struct tk5_algo_desc {
    uint32_t methods_va;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t evt_fn;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t pad_20;
    uint32_t pad_24;
    uint32_t fn_28;
    uint32_t fn_2c;
    uint32_t fn_30;
    uint32_t fn_34;
    uint32_t fn_38;
    uint32_t pad_3c;
    uint32_t pad_40;
    uint32_t tick_fn;
    uint32_t field_48;
    uint32_t field_4c;
} tk5_algo_desc_t;

int tk5_algo_desc_parse(tk5_algo_desc_t *out, const uint8_t *raw, size_t n);
int tk5_algo_desc_stock_ok(const tk5_algo_desc_t *d);
uint32_t tk5_algo_fn_28(int probe_ok);
uint32_t tk5_algo_fn_2c(void);
uint32_t tk5_algo_fn_34(void);
uint32_t tk5_algo_fn_38(void);
uint32_t tk5_algo_tick_cache(uint32_t cached, uint32_t sample);
int tk5_algo_evt_known(uint32_t cls);
uint32_t tk5_algo_enable_bits(uint32_t current, uint32_t mask);
uint32_t tk5_algo_disable_bits(uint32_t current, uint32_t mask);
int tk5_algo_slot_valid(uint32_t slot);

/* Device-side NON_MATCHING draft of FUN_01e16efc (Gate A 40).
 * Scoped temp: alloc(nbytes) → body(obj,nbytes) → release(obj); helpers declare-only. */
uint32_t tk5_algo_temp_alloc(uint32_t nbytes);   /* .lst call → VA 0x1E15BF4 */
void     tk5_algo_temp_body(void *obj, uint32_t nbytes); /* .lst ROM-range call */
void     tk5_algo_temp_release(void *obj);       /* .lst call → VA 0x1E15BB2 */
uint32_t tk5_algo_temp_scoped(void *obj, uint32_t nbytes);

/* Device-side NON_MATCHING draft of FUN_01e182ec (Gate A 44) — algo buffer reset. */
void tk5_algo_buf_reset(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e165d4 (Gate A 42) — triple range apply on arg.
 * Helper body now lives in algo_fw.c as NON_MATCHING draft of FUN_01e16558 (Gate A 48, stock_size
 * AUTHORITATIVE); triple's .lst calls rel −140/−152 + tail-goto rel −166 all resolve to VA 0x1E16558. */
uint32_t tk5_algo_range_apply(uint32_t c, uint32_t lo, uint32_t hi, void *arg); /* .lst call rel −140/−152 → VA 0x1E16558 */
uint32_t tk5_algo_range_triple(void *arg);

/* Device-side NON_MATCHING draft of FUN_01e16588 (Gate A stock_size=52 AUTHORITATIVE) —
 * halfword pair-walk verify leaf, sibling of tk5_algo_range_apply. Reuses the SAME declare-only
 * helpers: call1 next-insn PC-relative → VA 0x1E1651C (tk5_algo_range_put); call2 → VA 0x1E16418
 * (tk5_algo_range_get). Naive base+rel would mis-resolve to 0x1E16506 / 0x1E163F4 — next-insn rule
 * AUTHORITATIVE. Leaf: cur=base+2; i=0; while (i<count): put(h[cur-2]&0xFFFF0FFF, h[cur]); if bit12
 * set → advance only; else get(masked) != h[cur] → break; else cur+=4, i+=1. INCLUDE_ASM keep;
 * units.json kind not flipped (asm, stock_size=52). */
void tk5_algo_range_walk_verify(void *base, uint32_t count);

/* Declare-only helpers of tk5_algo_range_apply (bodies outside Gate A; next-insn PC-relative AUTHORITATIVE):
 * get: .lst +0x20 call rel −354 → VA 0x1E16418 (FUN_01e16418 size 68); put: .lst +0x2e tail-goto rel −108
 * → VA 0x1E1651C (FUN_01e1651c size 60). Naive base+rel would mis-resolve to 0x1E163F6 / 0x1E164EC. */
uint32_t tk5_algo_range_get(uint32_t key);                  /* .lst call → VA 0x1E16418 (declare-only) */
uint32_t tk5_algo_range_put(uint32_t key, uint32_t val);    /* .lst tail-goto → VA 0x1E1651C (declare-only) */
/* Device-side NON_MATCHING draft of FUN_01e35728 (Gate A 44) — walk table @0x1E385BA by key.
 * Gate A stock_size=44 AUTHORITATIVE; fully inline; INCLUDE_ASM keep. */
uint32_t tk5_algo_table_bind_by_key(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e1f2ba (Gate A 46) — float clamp leaf vs hi/lo bounds.
 * Helpers declare-only (bodies outside Gate A, no units.json rows): .lst call rel +48580/+48558, next-insn PC-relative → VA 0x1E2B092 / 0x1E2B08E. INCLUDE_ASM keep; units.json not flipped. */
int    tk5_algo_float_cmp_hi(uint32_t val_bits, uint32_t bound_bits); /* .lst call → VA 0x1E2B092 */
int    tk5_algo_float_cmp_lo(uint32_t val_bits, uint32_t bound_bits); /* .lst call → VA 0x1E2B08E */
void   tk5_algo_float_clamp_hi_lo(uint32_t *slot);

/* Device-side NON_MATCHING draft of FUN_01e359a0 (Gate A stock_size=46 AUTHORITATIVE) — list prev-or-0 leaf.
 * Helpers declare-only (bodies outside Gate A, no units.json rows): .lst call rel +2954354/+2954344,
 * next-insn PC-relative → VA 0x2106E24 / 0x2106E28. INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_rom_list_hook_a(uint32_t list_id);   /* .lst call → VA 0x2106E24 (ROM range) */
uint32_t tk5_algo_rom_list_hook_b(uint32_t list_id);   /* .lst call → VA 0x2106E28 (ROM range) */
uint32_t tk5_algo_list_prev_or_zero(void);

/* Device-side NON_MATCHING draft of FUN_01e3ab24 (Gate A stock_size=46 AUTHORITATIVE) — table-rank leaf.
 * Fully inline; no outside helpers: base literal 0x1148 (.lst +0x6 r2=4424), start index 20 (.lst +0x4 r3);
 * walk while (index-18)<31; first table[i]>key → low byte of (table[50]-steps); else 0.
 * INCLUDE_ASM keep; do not flip units.json kind. */
uint8_t tk5_algo_table_rank_gt(uint32_t key);

/* Device-side NON_MATCHING draft of FUN_01e3e85e (Gate A stock_size=46 AUTHORITATIVE) — bit-pair scan leaf.
 * Fully inline; no outside helpers: base literal 0x1C8028 (.lst +0x4 r2=1867816), mask=1<<bit over bits 0..7;
 * ([base+0]&mask)&[base+8] or ([base+36]&mask)&[base+40] → 1; else 0.
 * INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_algo_bitpair_any(void);

/* Device-side NON_MATCHING draft of FUN_01e3fde4 (Gate A stock_size=44 AUTHORITATIVE) —
 * tag b[obj+120]=5 then dispatch helper (FUN_01e3d87a @0x1E3D87A size 144, declare-only).
 * Stack args at call: [sp]=obj+120, [sp+4]=1, [sp+8]=sp+24; r0=word, r1=0, r2=lit 0x1E40C0A, r3=3.
 * INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_algo_tag5_dispatch_helper(uint32_t word, uint32_t a1, uint32_t lit,
                                       uint32_t a3); /* .lst call → VA 0x1E3D87A */
void tk5_algo_obj_tag5_dispatch(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e3557a (Gate A stock_size=96 AUTHORITATIVE) —
 * ctx pair walk/match; helper for 355da. Local declare-only alias of byte-feed `@0x1E01E62`
 * (power `tk5_pwr_rom_locked_byte_feed`). INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_algo_ctx_pair_helper(uint32_t a, uint32_t b, uint32_t arg); /* FUN_01e3557a deepened */

/* Device-side NON_MATCHING draft of FUN_01e355da (Gate A stock_size=40 AUTHORITATIVE) —
 * dual-path ctx dispatch leaf. Both .lst calls → deepened pair_helper `@0x1E3557A`.
 * Base literal 0x3504; path==1 uses [base+16]/[base+20], alt uses [base+4]/[base+8];
 * arg passed through as third argument. INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_algo_ctx_dual_dispatch(uint32_t arg);

/* Device-side NON_MATCHING draft of FUN_01e33c9e (Gate A stock_size=40 AUTHORITATIVE) — slot-A48 bind leaf.
 * Alloc declare-only → VA 0x1E32B3A (FUN_01e32b3a size 10); fill deepened as FUN_01e33b00 Gate A 24
 * (ABI r0=obj,r1=v,r2=add). Base literal 0xA48; store handle at +16; alloc failure → −12;
 * success → fill256(handle, handle+36, 256) and return 0. INCLUDE_ASM keep; do not flip units.json. */
uint32_t tk5_algo_slot_alloc124(uint32_t size);   /* .lst call → VA 0x1E32B3A */
void     tk5_algo_slot_fill256(void *obj, uint32_t v, uint32_t add); /* FUN_01e33b00 deepened Gate A 24 */
int32_t  tk5_algo_slot_a48_bind(void);

/* Device-side NON_MATCHING draft of FUN_01e3538e (Gate A stock_size=42 AUTHORITATIVE) —
 * dual-callback dispatch leaf. Fully inline; NO outside fixed-VA helpers: cb1/cb2 are
 * function pointers read from obj slots +4/+8 (.lst +0x4 r6=[r5+4], +0x18 r3=[r5+8]).
 * .lst: prologue [--sp]={rets,r9-r4}; r5=arg0 saved; cb1==0 → return 0;
 * call cb1(arg1): result!=1 → return 0; cb2==0 → return 0;
 * return cb2(arg1,arg2,arg3). Both .lst calls are register-indirect (call r6/call r3),
 * no direct targets exist. Matching-C unrealistic (fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; do not flip units.json kind. */
typedef uint32_t (*tk5_algo_cb1_fn)(uint32_t a1);
typedef uint32_t (*tk5_algo_cb2_fn)(uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t tk5_algo_obj_dual_cb(void *obj, uint32_t a1, uint32_t a2, uint32_t a3);

/* Device-side NON_MATCHING draft of FUN_01e31fa2 (Gate A stock_size=42 AUTHORITATIVE) —
 * algo obj bitfield+cb leaf. Helper declare-only: .lst +0x6 call rel −1108, next-insn
 * PC-relative → VA 0x1E31B56 (FUN_01e31b56 size 20); naive base+rel would mis-resolve to
 * 0x1E31B4E. Leaf: null-obj → return; gate20(obj) NULL → return; b[ret+579] = (old & 0xC3) |
 * ((idx<<2)&28); cb=[ret+580]; if cb!=0 → cb(h[base+44], idx). Register-indirect call, so no
 * fixed-VA helper for cb. Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped. */
void *tk5_algo_obj_gate20(void *obj);                     /* .lst → VA 0x1E31B56; body deepened (helper @0x1E2C00E declare-only) */
typedef void (*tk5_algo_obj_cb_fn)(uint32_t first, uint32_t idx);
void tk5_algo_obj_bit3_cb(void *obj, uint32_t idx);

/* Device-side NON_MATCHING draft of FUN_01e1ae8a (Gate A stock_size=42 AUTHORITATIVE) —
 * float60 prep/cmp/tail leaf. Helpers: call1 deepened `tk5_algo_f60_prep` → VA 0x1E2BD84
 * (FUN_01e2bd84 size 84); call2 → VA 0x1E2B3C2 (FUN_01e2b3c2 size 374 declare-only);
 * call3 deepened `tk5_algo_f60_tail` → VA 0x1E1AD62 (FUN_01e1ad62 size 296). Leaf: prep(d);
 * cmp(prep, 60.0f=0x42700000); tail(a, b, 10, c, cmp_result) — the 5th arg models .lst
 * +0x1c [sp]=r0 (stack slot from +0x2 sp−=4). Matching-C unrealistic → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_f60_prep(uint32_t d);                  /* FUN_01e2bd84 deepened Gate A 84; fully inline */
uint32_t tk5_algo_f60_cmp(uint32_t val_bits, uint32_t bound_bits); /* .lst call → VA 0x1E2B3C2 (declare-only) */
uint32_t tk5_algo_f60_tail(uint32_t a, uint32_t b, uint32_t ten, uint32_t c, uint32_t extra); /* FUN_01e1ad62 deepened Gate A 296 */
uint32_t tk5_algo_float60_then(uint32_t a, uint32_t b, uint32_t c, uint32_t d);

/* Declare-only helpers owned by FUN_01e1ad62 soft draft (outside that Gate A). */
uint32_t tk5_algo_f60_op_b95c(uint32_t x, uint32_t y); /* VA 0x1E2B95C size 322 */
uint32_t tk5_algo_f60_op_7226(uint32_t x);             /* VA 0x1E27226 size 68 */
uint32_t tk5_algo_f60_op_ad0c(uint32_t x, uint32_t y); /* VA 0x1E2AD0C size 362 */
uint32_t tk5_algo_f60_op_baa6(uint32_t x, uint32_t y); /* VA 0x1E2BAA6 size 8 */

/* Device-side NON_MATCHING draft of FUN_01e40bbc (Gate A stock_size=42 AUTHORITATIVE) —
 * algo obj method-arm leaf. Helpers declare-only (bodies outside Gate A): call1/call3
 * next-insn PC-relative → VA 0x1E3DAEA (FUN_01e3daea size 64, used twice); call2 → VA
 * 0x1E40B34 (FUN_01e40b34 size 20). Leaf: method_call([obj],8,obj+36); if b[obj+61]!=1 →
 * method_mid(obj,1); method_call([obj],18,0). Matching-C unrealistic → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_obj_method_call(uint32_t first, uint32_t second, uint32_t third); /* .lst call → VA 0x1E3DAEA (declare-only) */
void     tk5_algo_obj_method_mid(void *obj, uint32_t mode); /* FUN_01e40b34 deepened Gate A 20; clear bit at obj+116 */
void     tk5_algo_obj_method_arm(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e43f80 (Gate A stock_size=42 AUTHORITATIVE) —
 * slot registry bind leaf. Helpers declare-only (bodies outside Gate A): call1 reuses the sibling
 * tk5_algo_slot_alloc124 → VA 0x1E32B3A (FUN_01e32b3a size 10; here size arg = 0x68 = 104, not 0x124);
 * call2 next-insn PC-relative → VA 0x2106EF0 (ROM memset). Leaf: alloc(104); [0x3AB0+156]=handle;
 * if handle==0 → epilogue; rom_memset(handle, 0, 104); [handle+96]=0x1E036F6 (fn VA lit).
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_rom_memset(void *dst, int val, uint32_t n); /* .lst call → VA 0x2106EF0 (declare-only) */
void tk5_algo_slot_3ab0_bind(void);

/* Device-side NON_MATCHING draft of FUN_01e20f74 (Gate A stock_size=40 AUTHORITATIVE) —
 * algo key32 nibble-RMW leaf. Helpers declare-only (bodies outside Gate A): call1
 * next-insn PC-relative → VA 0x1E20E1A (FUN_01e20e1a size 16); call2 → VA 0x1E20EDE
 * (FUN_01e20ede size 26). Leaf: get(32,&slot); on miss return 0; else slot = (slot&0xf) |
 * ((bits<<4)&0xf0) mirroring insert(r4,p:4,l:28); put(32,slot); return put result.
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
int tk5_algo_key32_get(uint32_t key, uint8_t *out); /* .lst → VA 0x1E20E1A; body deepened (helper @0x1E20DDC declare-only) */
uint32_t tk5_algo_key32_put(uint32_t key, uint8_t val); /* .lst → VA 0x1E20EDE; body deepened (helper @0x1E20EA2 declare-only) */
uint32_t tk5_algo_key32_nibble_rmw(uint32_t bits);

/* Device-side NON_MATCHING draft of FUN_01e20f9c (Gate A stock_size=48 AUTHORITATIVE) —
 * algo key35 nibble-RMW leaf, sibling of tk5_algo_key32_nibble_rmw. Reuses the SAME declare-only
 * helpers: call1 next-insn PC-relative → VA 0x1E20E1A (tk5_algo_key32_get); call2 → VA 0x1E20EDE
 * (tk5_algo_key32_put). Naive base+rel would mis-resolve to 0x1E20E0E / 0x1E20EBA — next-insn rule
 * AUTHORITATIVE. Leaf: get(35,&slot); miss → return 0 (put NOT called on miss, mirroring sibling);
 * else slot=(slot&207)|((bits<<4)); put(35,slot.b0); epilogue normalizes put result to 1/0.
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_key35_nibble_rmw(uint32_t bits);

/* Device-side NON_MATCHING draft of FUN_01e444b8 (Gate A stock_size=40 AUTHORITATIVE) —
 * algo table rank>=key store leaf, sibling of tk5_algo_table_rank_gt. Fully inline; no outside
 * helpers: base literal 0x1710 (.lst +0x0), stride-20 word loads over 6 slots; first word >= key
 * → index (rank), else fallback 5; byte store @0x5604; returns rank. INCLUDE_ASM keep; do not
 * flip units.json kind. */
uint32_t tk5_algo_rank_ge_store(uint32_t key);

/* Device-side NON_MATCHING draft of FUN_01e3fd54 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo list find-by-half leaf, sibling of tk5_algo_list_prev_or_zero / tk5_algo_rank_ge_store.
 * Fully inline; no outside helpers: base literal 0x4F28 (.lst +0x2); flag b[base+114] gates
 * (0 → return 0); head=[base+116], sentinel=address base+116 (empty → return 0); walk
 * node=[node+0]; first h[node+116]==key → return node−52; miss → 0. INCLUDE_ASM keep; do not
 * flip units.json kind. */
uint32_t tk5_algo_list_find_by_half(uint32_t key);

/* Device-side NON_MATCHING draft of FUN_01e3f5a8 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo obj flag-probe leaf, sibling of tk5_algo_list_find_by_half / tk5_algo_rank_ge_store.
 * Helper declare-only (body outside Gate A): call at .lst +0x1a rel −2948, next-insn
 * PC-relative → VA 0x1E3EA42 (FUN_01e3ea42 size 62); naive base+rel would mis-resolve.
 * Leaf: head=*[obj+0]; b[head+347]==0 → 0; b[head+348]==1 → 0; ret=helper(obj,9);
 * return ((ret & 0xFF80) != 0) ? 1 : 0. INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_algo_obj_flag_helper(void *obj, uint32_t mode); /* .lst call → VA 0x1E3EA42 (declare-only) */
uint32_t tk5_algo_obj_flag_probe(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e41af6 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo arg-pack trampoline leaf, sibling of tk5_algo_obj_flag_probe. Helper declare-only
 * (body outside Gate A): .lst +0x28 call rel −20504, next-insn PC-relative → VA 0x1E3CB0A
 * (FUN_01e3cb0a stock_size=112 in units.json); naive base+rel would mis-resolve to 0x1E3CADE —
 * the next-insn rule is AUTHORITATIVE: 0x1E41AF6 + 0x2c − 20504 = 0x1E3CB0A. Leaf: saves a0/a1
 * (r5/r0, r4/r1); pulls 3 caller-stack args [sp+48]/[sp+44]/[sp+40]; packs frame slots
 * [sp+20]/[sp+16]/[sp+12] + orig r3/r2 at [sp+8]/[sp+4]; calls helper with lit args
 * r0=0x400006, r1=8, r2=0x2012, r3=saved a0, [sp]=saved a1; epilogue sp+=24 + restore.
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_pack_cb0a(uint32_t cmd, uint32_t len, uint32_t tag, void *saved_a0, void *saved_a1); /* .lst call → VA 0x1E3CB0A (declare-only) */
void tk5_algo_pack_call_cb0a(uint32_t a0, uint32_t a1);

/* Device-side NON_MATCHING draft of FUN_01e099e0 (Gate A stock_size=50 AUTHORITATIVE) —
 * algo table-slot probe leaf, sibling of tk5_algo_pack_call_cb0a / tk5_algo_obj_flag_probe.
 * Helpers declare-only (bodies outside Gate A): call1 next-insn PC-relative → VA 0x1E09660
 * (naive base+rel trap: 0x1E09650); call2 → VA 0x1E09808 (FUN_01e09808 size 58); call3 →
 * VA 0x1E098F4. Leaf: bind(desc-table VA 0x1E38640, handle slot 0x8B0); ret!=0 → −1;
 * else enable(*slot, 3): ==0 → b[ctx+1085]=1, return 0; !=0 → release(*slot), return −2.
 * r5 live-in (not set in the Gate A window) → ctx arg. Matching-C unrealistic →
 * NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
int32_t tk5_algo_table_slot_bind_helper(void *desc_table, void *handle_slot); /* .lst call → VA 0x1E09660 (declare-only) */
int32_t tk5_algo_table_slot_enable_helper(void *ptr, uint32_t mode);          /* .lst call → VA 0x1E09808 (declare-only) */
void    tk5_algo_table_slot_release_helper(void *ptr);                        /* .lst call → VA 0x1E098F4 (declare-only) */
int32_t tk5_algo_table_slot_probe(void *ctx);
/* Device-side NON_MATCHING draft of FUN_01e34eee (Gate A stock_size=52 AUTHORITATIVE) —
 * parse decimal digits from *pp, advance *pp, return accumulator. Fully inline.
 * INCLUDE_ASM keep; do not flip units.json. */
int32_t tk5_algo_parse_digits(uint8_t **pp);

/* Device-side NON_MATCHING draft of FUN_01e164e6 (Gate A stock_size=54 @ 0x1E164E6 AUTHORITATIVE) —
 * algo word-walk compare leaf, sibling of tk5_algo_range_walk_verify / tk5_algo_parse_digits.
 * Helpers declare-only (bodies outside Gate A, no units.json rows): call1 next-insn PC-relative
 * → VA 0x1E20FD6; call2 → VA 0x1E1EAA2; call3 (r1=r8 magic) → VA 0x1E20ACF. Naive base+rel would
 * mis-resolve to 0x1E2BAA6 / 0x1E2703A / 0x1E2B08E — next-insn rule AUTHORITATIVE. Magic literal:
 * r8=0x358637BD (=897988541, .lst +0xa). Leaf: i=−1; loop { i++; if (i>=count) return 0;
 * word=*words++; a=helper1(word, seed); b=helper2(a, seed); c=helper3(b, magic);
 * if ((int32_t)c <= −1) return seed; } — .lst is PRIMARY. Matching-C unrealistic (exact
 * PC-relative call encodings + fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, stock_size=54). */
uint32_t tk5_algo_word_walk_helper1(uint32_t word, uint32_t seed); /* .lst +0x1c call → VA 0x1E20FD6 (declare-only) */
uint32_t tk5_algo_word_walk_helper2(uint32_t prev, uint32_t seed); /* .lst +0x20 call → VA 0x1E1EAA2 (declare-only) */
int32_t  tk5_algo_word_walk_magic_cmp(uint32_t prev, uint32_t magic); /* .lst +0x26 call (r1=r8) → VA 0x1E20ACF (declare-only) */
uint32_t tk5_algo_word_walk_cmp(uint32_t seed, const uint32_t *words, uint32_t count);

/* Device-side NON_MATCHING draft of FUN_01e35c3a (Gate A stock_size=54 @ 0x1E35C3A AUTHORITATIVE) —
 * algo wildcard byte-walk compare leaf, sibling of tk5_algo_word_walk_cmp / tk5_algo_parse_digits.
 * Fully inline: no helpers/calls (size rule). Leaf semantics: i=0; loop { x=a[i]; y=b[i];
 * if x==0 → (y==0 ? ret 0 : ret i+1); if y==0 → ret i+1; wildcards x=='*' (42), x=='?' (63),
 * y=='*' (42) skip equality; if x==y continue; if y!='?' (63) → ret i+1; i++; while i != 0xFFFFFFFF
 * (wrap → ret 0). Return 0 means match, else mismatch length i+1. Matching-C unrealistic (fixed
 * register assignment + wrap-only loop exit encoding) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=54). */
uint32_t tk5_algo_wildcard_byte_cmp(const uint8_t *a, const uint8_t *b);

/* Device-side NON_MATCHING draft of FUN_01e19a8e (Gate A stock_size=26 @ 0x1E19A8E
 * AUTHORITATIVE) — nbytes=a*b alloc + optional ROM zero-fill; return ptr. Helpers
 * declare-only: tk5_algo_call_15c04 @0x1E15C04 (gap); tk5_algo_rom_20ed462 @0x20ED462
 * (97 f3 tag; ≠ tk5_algo_rom_memset@0x2106EF0). INCLUDE_ASM keep. */
uint32_t tk5_algo_call_19a8e(uint32_t a, uint32_t b); /* FUN_01e19a8e deepened */
/* Device-side NON_MATCHING draft of FUN_01e1af74 (Gate A stock_size=54 AUTHORITATIVE) —
 * alloc/fill object with −1.0f slots; @0x1E19A8E deepened above; @0x1E15BD4 declare-only.
 * INCLUDE_ASM keep. */
void     tk5_algo_call_15bd4(uint32_t obj);           /* .lst +0x2c bf f3 → VA 0x1E15BD4 (declare-only) */
uint32_t tk5_algo_obj_alloc_fill_f1(uint32_t a0);

/* Device-side NON_MATCHING draft of FUN_01e01e18 (Gate A stock_size=74 AUTHORITATIVE) —
 * xor byte walk + LFSR key update; fully inline. INCLUDE_ASM keep. */
void tk5_algo_call_01e18(uint32_t packed, void *dst, uint32_t n, uint32_t z); /* FUN_01e01e18 deepened */
/* Device-side NON_MATCHING draft of FUN_01e42ea0 (Gate A stock_size=54 AUTHORITATIVE) —
 * xor-keyed chunked xfer loop. Helper deepened `@0x1E01E18`. INCLUDE_ASM keep. */
void tk5_algo_xor_chunk_xfer(uint32_t xor_key, void *dst, uint32_t len, void *src, uint32_t max_chunk);

/* Device-side NON_MATCHING draft of FUN_01e3c916 (Gate A stock_size=56 AUTHORITATIVE @ 0x1E3C916) —
 * algo table@1148 half-pack then emit leaf, sibling of tk5_algo_table_rank_gt / tk5_algo_xor_chunk_xfer.
 * Helpers declare-only: call1 reuses the power-home byte-feed symbol tk5_pwr_rom_locked_byte_feed(src,len)→u32
 * → VA 0x1E01E62 (`be f3` next-insn PC-relative: 0x1E3C916+0x22+4−240346; extern declared in algo_fw.c —
 * do NOT #include power_events_fw.h); call2 tk5_algo_call_35320(code,frame,n) → VA 0x1E35320 (`bf f3`
 * next-insn: 0x1E3C916+0x30+4−30250; naive base+rel would mis-resolve to 0x1E3531C). Leaf returns uint32_t
 * per .lst — r0 live at epilogue (early path returns base lit 0x1148; body path returns the call2 result;
 * Ghidra wave105-force.txt corroborates `return uVar1`); prep "Suggested: void" deviation documented.
 * Matching-C unrealistic (exact call encodings + tagged stack pointer sp|2) → NON_MATCHING; INCLUDE_ASM
 * keep; units.json kind not flipped (`asm`, stock_size=56). */
uint32_t tk5_algo_call_35320(uint32_t code, void *frame, uint32_t n); /* .lst +0x30 call → VA 0x1E35320 (declare-only) */
uint32_t tk5_algo_table1148_half_pack_emit(void);

/* Device-side NON_MATCHING draft of FUN_01e41108 (Gate A stock_size=56 AUTHORITATIVE @ 0x1E41108) —
 * algo obj half-scale store leaf, sibling of tk5_algo_wildcard_byte_cmp / tk5_algo_table1148_half_pack_emit.
 * Fully inline; no helpers/calls (size rule). nibble=(b[obj+21]>>4)&14; scale=h[0x1E3F970+nibble];
 * v10=h[obj+10](u); v12=h[obj+12](u); r1=((scale+500)*v10*(v12+1)*1250)/1000000 (wraps mod 2^32,
 * unsigned div); r1=(r1<<1)+2; h[obj+22]=r1 (halfword store). Matching-C unrealistic → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=56). */
void tk5_algo_obj_half_scale_store(uint8_t *obj);

/* Device-side NON_MATCHING draft of FUN_01e419E8 (Gate A stock_size=58 @ 0x1E419E8 AUTHORITATIVE) —
 * algo half@1608 gate-pack leaf, sibling of tk5_algo_list_find_by_half / tk5_algo_obj_half_scale_store.
 * key = h[0x1608] (lit base; .lst +0x4/+0xa). call1 REUSES the existing tk5_algo_list_find_by_half(uint32_t)→u32
 * (.lst +0x16 rel −7342 → VA 0x1E3FD54, next-insn rule — do NOT invent a second alias). Miss (found==0) →
 * return −1 (+0x1a/+0x34); hit packs stock-ABI frame slots [sp+8]/[sp+4]/[sp] = a3/a2/a1 and sets
 * r2=lit 0x1E37908 (hex annotation authoritative over objdump's +1 decimal display), r1=70, r3=saved a0,
 * then calls declare-only tk5_algo_call_3fd92 (.lst +0x2c rel −7302 → VA 0x1E3FD92, FUN_01e3fd92
 * stock_size=82 outside Gate A; next-insn rule: 0x1E419E8+0x2c+4−7302) with r0=found live from call1;
 * returns 0 on hit (+0x30). Matching-C unrealistic (exact PC-relative call encodings + fixed register
 * assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=58). */
uint32_t tk5_algo_call_3fd92(uint32_t found, uint32_t code70, void *lit_base, /* .lst +0x2c call → VA 0x1E3FD92 (declare-only) */
                             void *saved_a0, void *saved_a1, void *saved_a2, void *saved_a3);
int32_t tk5_algo_half1608_gate_pack(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);

/* Device-side NON_MATCHING draft of FUN_01e3fa00 (Gate A stock_size=60 @ 0x1E3FA00 AUTHORITATIVE) —
 * teardown slot head *[0x160C]: free sub-obj, clear +20, free node, clear head fields, free head.
 * Helpers declare-only @0x1E3D0CE / @0x1E035A0 / @0x1E035A6 (c3==c4 same VA). INCLUDE_ASM keep. */
void tk5_algo_call_3d0ce(uint32_t p); /* .lst +0x14 bf f3 → VA 0x1E3D0CE (declare-only; stock_size=228) */
void tk5_algo_call_035a0(uint32_t p); /* .lst +0x1c be f3 → VA 0x1E035A0 (declare-only; stock_size=6) */
void tk5_algo_call_035a6(uint32_t p); /* .lst +0x26/+0x34 be f3 → VA 0x1E035A6 (declare-only; stock_size=10) */
void tk5_algo_slot160c_teardown(void);

/* Device-side NON_MATCHING draft of FUN_01e4009e (Gate A stock_size=60 @ 0x1E4009E AUTHORITATIVE) —
 * algo obj mode@+60 arm; helpers declare-only @0x1E157E4 / @0x1E3CBC6. INCLUDE_ASM keep. */
void tk5_algo_call_157e4(uint32_t lit); /* .lst +0x22 be f3 → VA 0x1E157E4 (declare-only) */
void tk5_algo_call_3cbc6(uint32_t code5, void *lit, uint32_t zero,
                         uint32_t saved168, uint32_t tag); /* .lst +0x34 bf f3 → VA 0x1E3CBC6 */
void tk5_algo_obj_mode8_arm(uint8_t *obj, uint32_t tag);

/* Device-side NON_MATCHING draft of FUN_01e16e6a (Gate A stock_size=20 @ 0x1E16E6A AUTHORITATIVE) —
 * dual release via REUSE tk5_algo_call_15bd4 @0x1E15BD4 (both sites). INCLUDE_ASM keep. */
void tk5_algo_call_16e6a(uint32_t p);

/* Device-side NON_MATCHING draft of FUN_01e1dad8 (Gate A stock_size=58 @ 0x1E1DAD8 AUTHORITATIVE) —
 * algo obj field-release walk. REUSE tk5_algo_call_15bd4 @0x1E15BD4 (existing declare-only;
 * ≠ mid-entry of FUN_01e15bd8 @0x1E15BD8). Calls deepened tk5_algo_call_16e6a @0x1E16E6A.
 * INCLUDE_ASM keep. */
void tk5_algo_obj_release_fields(uint32_t *obj);

/* Device-side NON_MATCHING draft of FUN_01e03576 (Gate A stock_size=32 @ 0x1E03576 AUTHORITATIVE) —
 * circular DLL drain: unlink each node (+0=next/+4=prev), isolate, free via declare-only
 * tk5_algo_call_034fa @0x1E034FA (bare call next-insn 0x1E03576+0x16+2-148), walk next until sentinel.
 * INCLUDE_ASM keep. */
void tk5_algo_call_034fa(uint32_t node); /* .lst +0x16 bare call → VA 0x1E034FA (declare-only; stock_size=122) */
void tk5_algo_list_drain_03576(uint32_t *sentinel);

/* Device-side NON_MATCHING draft of FUN_01e3caf6 (Gate A stock_size=20 @ 0x1E3CAF6 AUTHORITATIVE) —
 * absolute byte saturate-bump at lit 0x4E6C: if b[0x4E6C]!=255 then b[0x4E6C]+=1; rts.
 * Zero-call fully-inline; arity void(void). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_byte_bump_caf6(void);

/* Device-side NON_MATCHING draft of FUN_01e182dc (Gate A stock_size=16 @ 0x1E182DC AUTHORITATIVE) —
 * null-guard then zero word [obj+16], half [obj+40], words [obj+32]/[obj+28]/[obj+24].
 * Zero-call fully-inline (rts @+0xe); arity void(void *obj). Sibling of tk5_algo_buf_reset
 * (@0x1E182EC). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_clear_fields_182dc(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e3ca18 (Gate A 16) — store cb @0x1E033E6 into [0x1548]. */
void tk5_algo_slot_cb_3ca18(void);

/* Device-side NON_MATCHING draft of FUN_01e3c904 (Gate A stock_size=18 @ 0x1E3C904 AUTHORITATIVE) —
 * gate byte b[0x1148+12]: if non-zero, rts with no store; else add live-in r0 into unsigned
 * halfword h[0x1148+10] and store truncated half. Zero-call fully-inline (rts @+0x10);
 * arity void(uint32_t v). Sibling of tk5_algo_table1148_half_pack_emit (same 0x1148 gate).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=18). */
void tk5_algo_half1148_add_c904(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e16690 (Gate A stock_size=16 @ 0x1E16690 AUTHORITATIVE) —
 * pack three low bytes into one word: ((a&0xff)<<16)|((b&0xff)<<8)|(c&0xff).
 * Zero-call fully-inline (rts @+0xe); arity uint32_t(a,b,c) from live-in r0/r1/r2.
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_pack3_16690(uint32_t a, uint32_t b, uint32_t c);

/* Device-side NON_MATCHING draft of FUN_01e33b9c (Gate A stock_size=22 @ 0x1E33B9C AUTHORITATIVE) —
 * null-guard obj; delta = word[obj+28]-word[obj+24]; return 0 if delta < lim else delta.
 * Zero-call fully-inline (rts @+0x10/+0x14); arity uint32_t(obj, lim) from live-in r0/r1.
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_obj_span_ge_33b9c(void *obj, uint32_t lim);

/* Device-side NON_MATCHING draft of FUN_01e3a5f8 (Gate A stock_size=28 @ 0x1E3A5F8 AUTHORITATIVE) —
 * absolute table@0x1148 scale leaf: clear b[base+15]; store low byte of (v / 1000000u) at
 * b[base+6]; store 10 at b[base+7]. Zero-call fully-inline (rts @+0x1a); arity void(uint32_t v)
 * from live-in r0 dividend. Sibling of tk5_algo_half1148_add_c904 / tk5_algo_table1148_half_pack_emit
 * (same 0x1148 lit). INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=28). */
void tk5_algo_table1148_scale_a5f8(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e3e840 (Gate A stock_size=30 @ 0x1E3E840 AUTHORITATIVE) —
 * obj leaf: load half h[0x1148+10], negate, load *[obj], <<20, signed / 24000 (0x5DC0), store
 * word[obj+292]. Zero-call fully-inline (rts @+0x1c); arity void(void *obj) from live-in r0.
 * Sibling of tk5_algo_table1148_scale_a5f8 / half1148_add_c904 (same 0x1148 lit).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=30). */
void tk5_algo_obj_scale_e840(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e35848 (Gate A stock_size=26 @ 0x1E35848 AUTHORITATIVE) —
 * halfword membership scan over table @0x1E385BA (step +4): seed r2=102, then h[r1++=4] until
 * half==0 terminator; return 1 if any value equals live-in needle else 0. Zero-call dual-rts
 * (+0x14 fail / +0x18 hit); arity uint32_t(uint32_t needle). Sibling table of
 * tk5_algo_table_bind_by_key (same 0x1E385BA lit / seed 102). INCLUDE_ASM keep; units.json
 * kind not flipped (`asm`, stock_size=26). */
uint32_t tk5_algo_half_scan_5848(uint32_t needle);

/* Device-side NON_MATCHING draft of FUN_01e3d2c0 (Gate A stock_size=68 @ 0x1E3D2C0 AUTHORITATIVE) —
 * zero-call clamp vs absolute table@0x1148 then store byte[obj+471] + word[obj+288].
 * Live-ins r0=obj r1=v (signed compares). Clamp chain: raw store → [0,10] → min(b[0x1148+3])
 * unless that max==255 → min(sign-ext(v.b0), h[0x1148]>>12); final byte+word stores.
 * Arity void*(obj,v); r0=obj live at {pc,r4} epilogue. Sibling of half1148 / table1148_scale
 * (same 0x1148 lit). INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=68). */
void *tk5_algo_obj_clamp_store_d2c0(void *obj, int32_t v);

#ifdef __cplusplus
}
#endif

#endif

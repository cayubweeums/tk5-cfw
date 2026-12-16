/* NON_MATCHING — history hi=5 opener map companion to history_fw.h.
 * MATCHING openers remain in asm/. Host: parity/ycbt_history_dispatch.c
 *
 * Cite-only deepening (2026-12-14):
 * - Orbit day = max(SPORT sum, ALL STEPS@4); RAM 0x2764 — history_fw.h / NAMED-RAM.
 * - SLEEP≠Nap F5; never send history-delete 0x054x unless asked; BODY→body_history.
 */
#include "history_fw.h"

#include <stddef.h>

typedef struct {
    uint16_t ftype;
    uint8_t stream_id; /* FUN_01e1095e param */
    uint8_t fatfs_slot; /* FUN_01e044b0; 0xff = special */
    uint8_t record_b;   /* 0 = variable */
    const char *name;
} tk5_hist_row_t;

static const tk5_hist_row_t k_rows[] = {
    {0x0502u, 0x00u, 4u, 14u, "SPORT"},
    {0x0504u, 0x01u, 0xffu, 0u, "SLEEP"},
    {0x0506u, 0x02u, 1u, 6u, "HEART"},
    {0x0508u, 0x03u, 2u, 8u, "BLOOD"},
    {0x0509u, 0x15u, 3u, 20u, "ALL"},
    {0x0533u, 0x18u, 8u, 28u, "BODY"},
};

const char *tk5_history_name(uint16_t ftype)
{
    size_t i;
    for (i = 0; i < sizeof(k_rows) / sizeof(k_rows[0]); i++) {
        if (k_rows[i].ftype == ftype)
            return k_rows[i].name;
    }
    return NULL;
}

int tk5_history_stream_id(uint16_t ftype)
{
    size_t i;
    for (i = 0; i < sizeof(k_rows) / sizeof(k_rows[0]); i++) {
        if (k_rows[i].ftype == ftype)
            return (int)k_rows[i].stream_id;
    }
    return -1;
}

/* ---- Device-side readable draft: FUN_01e1155e @ 0x1E1155E, Gate A stock_size=42.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e1155e.lst
 * (source=asm/FUN_01e1155e.s nbytes=42 stock_vma=0x1E1155E; report.json: ours==stock,
 * sha c8831671…edb50, match_pct=100.0). units.json NOT flipped; INCLUDE_ASM keep.
 * No flash/OTA/AE00. Tail-goto target lies outside Gate A → declare-only, no invented bytes.
 * History map: hi=5 lo=0x1f → 5-byte config (HISTORY-HANDLERS-MAP.md line 83).
 *
 * CFG per .lst (offsets are byte offsets into the 42-byte Gate A body):
 *   +0x00 01 f9 04 90    r1 = b[r9+4] (u)      ; enable/flag byte load from payload
 *   +0x04 10 70           r0 = 1
 *   +0x06 01 32           if (r1 != 0) goto a  ; skip the zeroing when raw byte != 0
 *   +0x08 00 70           r0 = 0               ; raw == 0 → normalized 0
 *   +0x0a a1 fc 26 01     r1 = r10 + 294       ; state-block base materialization
 *   +0x0e 08 62           b[r1+0] = r0         ; normalized enable store @294
 *   +0x10 00 f9 05 90     r0 = b[r9+5] (u)     ; payload byte 0
 *   +0x14 18 62           b[r1+1] = r0         ; → @295
 *   +0x16 00 f9 06 90     r0 = b[r9+6] (u)     ; payload byte 1
 *   +0x1a 28 62           b[r1+2] = r0         ; → @296
 *   +0x1c 00 f9 07 90     r0 = b[r9+7] (u)     ; payload byte 2
 *   +0x20 38 62           b[r1+3] = r0         ; → @297
 *   +0x22 00 f9 08 90     r0 = b[r9+8] (u)     ; payload byte 3
 *   +0x26 48 62           b[r1+4] = r0         ; → @298; 5-byte config copy complete
 *   +0x28 0f 18           goto tail            ; target outside Gate A → declare-only
 */
#define TK5_HIST_CFG_ENABLE_PAYLOAD_OFF 4u /* b[r9+4], .lst +0x00 */
#define TK5_HIST_CFG_STATE_BASE_OFF   294u /* r1 = r10 + 294, .lst +0x0a */

/* Declare-only host-side names — NOT stock symbols; semantics not absorbed
 * this window (same convention as the hrmonitor_fw.c / adc_fw.c drafts). */
extern void tk5_hist_cfg_store_b(uint32_t off_from_state_base, uint8_t val);
extern void tk5_history_hi5_tail_goto(void); /* +0x28, outside Gate A */

void tk5_history_hi5_config_apply(const uint8_t *payload)
{
    uint8_t enable_norm; /* +0x04..+0x08: raw!=0 → 1 else 0 (normalization branch) */

    enable_norm = (payload[TK5_HIST_CFG_ENABLE_PAYLOAD_OFF] != 0u) ? 1u : 0u;
    tk5_hist_cfg_store_b(TK5_HIST_CFG_STATE_BASE_OFF + 0u, enable_norm); /* +0x0e */
    tk5_hist_cfg_store_b(TK5_HIST_CFG_STATE_BASE_OFF + 1u, payload[5]);   /* +0x14 */
    tk5_hist_cfg_store_b(TK5_HIST_CFG_STATE_BASE_OFF + 2u, payload[6]);   /* +0x1a */
    tk5_hist_cfg_store_b(TK5_HIST_CFG_STATE_BASE_OFF + 3u, payload[7]);   /* +0x20 */
    tk5_hist_cfg_store_b(TK5_HIST_CFG_STATE_BASE_OFF + 4u, payload[8]);   /* +0x26 */
    tk5_history_hi5_tail_goto();                                          /* +0x28 declare-only */
}

/* Declare-only helpers outside Gate A (FUN_01e101b8 rel calls). */
uint32_t tk5_hist_epilogue_prep(void);                 /* .lst call @+0 */
void     tk5_hist_epilogue_pair_a(uint32_t a, uint32_t b); /* .lst @+0xa */
void     tk5_hist_epilogue_pair_b(uint32_t a, uint32_t b); /* .lst @+0x12 */

/* Device-side draft of FUN_01e101b8 (Gate A 42) — stream epilogue / counter bump.
 * .lst: prep→h[r4+12]; pair_a(r5,r6); pair_b(r5,r6); [r9+204]+=r10; h[+10]++; epilogue.
 * INCLUDE_ASM keep. */
void tk5_hist_stream_epilogue(volatile uint16_t *half_r4,
                              uint32_t arg_r5, uint32_t arg_r6,
                              volatile uint32_t *base_r9,
                              uint32_t add_r10)
{
    uint32_t v;
    volatile uint32_t *slot;
    uint16_t ctr;

    v = tk5_hist_epilogue_prep();                          /* .lst 0x0 */
    half_r4[12 / 2] = (uint16_t)v;                         /* .lst h[r4+12]=r0 */
    tk5_hist_epilogue_pair_a(arg_r5, arg_r6);              /* .lst 0x6–0xa */
    tk5_hist_epilogue_pair_b(arg_r5, arg_r6);              /* .lst 0xe–0x12 */
    slot = (volatile uint32_t *)(uintptr_t)((uintptr_t)base_r9 + 204u); /* .lst r9+204 */
    *slot = *slot + add_r10;                               /* .lst [r0]+=r10 */
    ctr = ((volatile uint16_t *)(uintptr_t)slot)[10 / 2];   /* .lst h[r0+10] */
    ((volatile uint16_t *)(uintptr_t)slot)[10 / 2] = (uint16_t)(ctr + 1u);
    /* .lst sp+=180 / restore — frame epilogue; not modeled */
}

/* ---- Device-side readable draft: FUN_01e11588 @ 0x1E11588, Gate A stock_size=48.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e11588.lst
 * (source=asm/FUN_01e11588.s nbytes=48 stock_vma=0x1E11588; report.json: ours==stock,
 * sha 9b5667fa…fbc, match_pct=100.0, identical=true). units.json NOT flipped; INCLUDE_ASM keep.
 * No flash/OTA/AE00. Both call helpers and the tail-goto target lie outside Gate A
 * → declare-only, no invented bytes. Next-insn PC-relative AUTHORITATIVE:
 * next = call_site+4 (do NOT use naive base+rel or call_site+2).
 * History map: hi=5 flag byte b[r9+4] selects bit13 form of state word @56;
 * payload byte b[r9+5] mirrored to halfword @284 (HISTORY-HANDLERS-MAP.md).
 *
 * CFG per .lst (offsets are byte offsets into the 48-byte Gate A body):
 *   +0x00 00 f9 05 90    r0 = b[r9+5] (u)        ; payload flag byte load
 *   +0x04 10 f7 1c a1    h[r10+284] = r0         ; halfword store @284
 *   +0x08 00 f6 38 a0    r0 = [r10+56]           ; state word load
 *   +0x0c 02 f9 04 90    r2 = b[r9+4] (u)        ; raw selector byte
 *   +0x10 31 fd 20 0a    r1 = r0 & 0xFFFFDFFF    ; clear bit13 of loaded word
 *   +0x14 90 b6          r0 |= 8192              ; set bit13 (1<<13)
 *   +0x16 01 34          if (r2 != 0) goto +0x1a ; raw!=0 → keep set form
 *   +0x18 10 08          r0 = r1                 ; raw==0 → cleared form
 *   +0x1a 10 f6 38 a0    [r10+56] = r0           ; word store-back
 *   +0x1e 1e c0          r0 = sp + 12            ; frame-relative arg setup (not modeled)
 *   +0x20 11 a3          r1 = sp + 49            ; frame-relative arg setup (not modeled)
 *   +0x22 12 70          r2 = 1                  ; imm arg setup (not modeled)
 *   +0x24 bf f3 66 ed    call → VA 0x1E0F07C     ; next=call_site+4 AUTHORITATIVE
 *                                                ; (naive base+rel would mis-resolve)
 *   +0x28 bf f3 65 e6    call → VA 0x1E0E27E     ; same next-insn rule
 *   +0x2c ff f3 c1 fa    goto → VA 0x1E10B3A     ; tail-goto, outside Gate A = declare-only
 */
#define TK5_HIST_FLAG13_SRC_BYTE_OFF      5u /* b[r9+5], .lst +0x00 */
#define TK5_HIST_FLAG13_COND_BYTE_OFF     4u /* b[r9+4], .lst +0x0c (selector; NOT +4 of this fn's base) */
#define TK5_HIST_FLAG13_DST_HALF_OFF    284u /* h[r10+284], .lst +0x04 */
#define TK5_HIST_FLAG13_STATE_WORD_OFF   56u /* [r10+56], .lst +0x08 / +0x1a */
#define TK5_BIT13_CLEAR_MASK         0xFFFFDFFFu /* .lst r1 = r0 & 4294959103 */
#define TK5_BIT13_SET_VALUE             8192u /* .lst r0 |= 8192 */

/* Declare-only host-side names — NOT stock symbols; semantics not absorbed
 * this window (same convention as the sibling hi5/epilogue drafts). */
extern void tk5_hist_flag13_call_a(void);       /* call @+0x24 → VA 0x1E0F07C, outside Gate A */
extern void tk5_hist_flag13_call_b(void);       /* call @+0x28 → VA 0x1E0E27E, outside Gate A */
extern void tk5_hist_flag13_tail_goto(void);    /* goto @+0x2c → VA 0x1E10B3A, outside Gate A */

void tk5_history_flag13_then_epilogue(volatile uint8_t *src_r9, volatile uint8_t *dst_r10)
{
    uint32_t word;     /* [r10+56] loaded value, .lst +0x08 */
    uint32_t cleared;  /* r1 = word & ~bit13 form, .lst +0x10 */
    uint32_t selected; /* form written back, .lst +0x1a */
    uint8_t cond;      /* b[r9+4] raw selector byte, .lst +0x0c */

    *(volatile uint16_t *)(uintptr_t)(dst_r10 + TK5_HIST_FLAG13_DST_HALF_OFF) =
        src_r9[TK5_HIST_FLAG13_SRC_BYTE_OFF]; /* .lst +0x00 load → +0x04 halfword store */

    word = *(volatile uint32_t *)(uintptr_t)(dst_r10 + TK5_HIST_FLAG13_STATE_WORD_OFF); /* .lst +0x08 */
    cond = src_r9[TK5_HIST_FLAG13_COND_BYTE_OFF];                                       /* .lst +0x0c */
    cleared = word & TK5_BIT13_CLEAR_MASK;                                              /* .lst +0x10 */
    selected = word | TK5_BIT13_SET_VALUE;                                              /* .lst +0x14 */
    if (cond == 0u) {                                                                   /* .lst +0x16/+0x18 */
        selected = cleared;
    }
    *(volatile uint32_t *)(uintptr_t)(dst_r10 + TK5_HIST_FLAG13_STATE_WORD_OFF) = selected; /* .lst +0x1a */

    /* +0x1e..+0x22: r0=sp+12 / r1=sp+49 / r2=1 — frame-relative arg setup, not modeled on host. */
    tk5_hist_flag13_call_a();    /* .lst +0x24 → VA 0x1E0F07C (next-insn PC-relative AUTHORITATIVE) */
    tk5_hist_flag13_call_b();    /* .lst +0x28 → VA 0x1E0E27E */
    tk5_hist_flag13_tail_goto(); /* .lst +0x2c → VA 0x1E10B3A (tail-goto, declare-only) */
}

/* ---- Device-side readable draft: FUN_01e1146e @ 0x1E1146E, Gate A stock_size=50.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e1146e.lst
 * (source=asm/FUN_01e1146e.s nbytes=50 stock_vma=0x1E1146E; report.json lines
 * 11532–11548: ours_len=50, matched_bytes=50/50, match_pct=100.0, identical=true,
 * sha 20b63f56…d3740). units.json NOT flipped; INCLUDE_ASM keep (kind stays asm).
 * No flash/OTA/AE00. The call helper + both branch targets lie outside Gate A
 * → declare-only, no invented bytes. Next-insn PC-relative AUTHORITATIVE:
 * next = call_site+4 (do NOT use naive base+rel or call_site+2).
 * History map: stage-nibble byte b[r9+4] must be <=5; success mirrors it to
 * b[r10+253] and absolute RAM 0x4A70+124=0x4AEC; fail sets frame slot b[sp+49]=1.
 *
 * CFG per .lst (offsets are byte offsets into the 50-byte Gate A body):
 *   +0x00 00 f9 04 90       r0 = b[r9+4] (u)          ; stage-nibble source byte load
 *   +0x04 50 e0 09 80       if (r0 > 5) goto +0x1a    ; >5 → fail path
 *   +0x08 10 f9 fd a0       b[r10+253] = r0           ; success: dst mirror store @253
 *   +0x0c c1 ff 70 4a 00 00 r1 = 19056 (0x4A70)       ; absolute RAM base materialization
 *   +0x12 10 f9 7c 10       b[r1+124] = r0            ; → abs 0x4A70+124 = 0x4AEC
 *   +0x16 14 70             r4 = 1                    ; success flag
 *   +0x18 04 18             goto +0x22                ; internal join (in body)
 *   +0x1a 10 70             r0 = 1                    ; fail path: imm 1
 *   +0x1c d0 f5 31 00       b[sp+49] = r0             ; fail flag into frame slot (sp-relative)
 *   +0x20 04 70             r4 = 0                    ; fail flag
 *   +0x22 c0 a0             r0 = sp + 12              ; frame-relative arg setup (not modeled)
 *   +0x24 11 a3             r1 = sp + 49              ; frame-relative arg setup (not modeled)
 *   +0x26 12 70             r2 = 1                    ; imm arg setup (not modeled)
 *   +0x28 bf f3 f1 ed       call → VA 0x1E0F07C       ; FUN_01e0f07c (size 86); next=call_site+4 AUTHORITATIVE:
 *                            ;                         ; (0x1E1146E+0x28+4) − 9246 = 0x1E0F07C ✓; REUSE of
 *                            ;                         ; sibling 11588's declare-only tk5_hist_flag13_call_a (same VA/helper)
 *   +0x2c 8a 38             if (r4 != 0) goto +0x142  ; success branch target body+0x142 = outside Gate A → declare-only
 *   +0x2e ff f3 4d fb       goto → VA 0x1E10B38       ; fail tail-goto, outside Gate A → declare-only;
 *                            ;                         ; ≠ sibling 11588's tail-goto @0x1E10B3A (different functions)
 */
#define TK5_HIST_STAGE_SRC_BYTE_OFF     4u /* b[r9+4], .lst +0x00 */
#define TK5_HIST_STAGE_MAX_VALID_NIBBLE 5u /* if (r0 > 5), .lst +0x04 */
#define TK5_HIST_STAGE_DST_MIRROR_OFF 253u /* b[r10+253], .lst +0x08 */
#define TK5_HIST_STAGE_ABS_RAM_BASE  0x4A70u /* r1 = 19056, .lst +0x0c */
#define TK5_HIST_STAGE_ABS_RAM_OFF     124u /* b[r1+124], .lst +0x12 → abs 0x4AEC */
#define TK5_HIST_STAGE_FAIL_SLOT_OFF    49u /* b[sp+49]=1, .lst +0x1c (frame slot) */

/* Declare-only host-side names — NOT stock symbols; semantics not absorbed
 * this window (same convention as the sibling flag13/hi5 drafts). Call helper
 * tk5_hist_flag13_call_a is REUSED from the 11588 sibling above: identical
 * VA 0x1E0F07C (FUN_01e0f07c, size 86) — no new extern for it here. */
extern void tk5_history_stage_fail_flag_store(void); /* b[sp+49]=1, .lst +0x1c — frame slot; sp not host-addressable */
extern void tk5_history_stage_nibble_ok_branch(void); /* if(r4!=0) goto @+0x2c → body+0x142, outside Gate A */
extern void tk5_history_stage_nibble_tail_goto(void); /* tail-goto @+0x2e → VA 0x1E10B38, outside Gate A (≠11588 @0x1E10B3A) */

uint32_t tk5_history_stage_nibble_mirror(volatile uint8_t *src_r9, volatile uint8_t *dst_r10)
{
    uint8_t raw;      /* r0 = b[r9+4], .lst +0x00 */
    uint32_t flag_r4; /* r4 success/fail flag — host-side readability mirror */

    raw = src_r9[TK5_HIST_STAGE_SRC_BYTE_OFF]; /* .lst +0x00 */
    if (raw > TK5_HIST_STAGE_MAX_VALID_NIBBLE) {                    /* .lst +0x04: if (r0 > 5) goto +0x1a */
        tk5_history_stage_fail_flag_store();                        /* .lst +0x1c: b[sp+49]=1 (frame slot store) */
        flag_r4 = 0u;                                               /* .lst +0x20: r4 = 0 */
    } else {
        dst_r10[TK5_HIST_STAGE_DST_MIRROR_OFF] = raw;               /* .lst +0x08: b[r10+253]=r0 */
        *(volatile uint8_t *)(uintptr_t)(TK5_HIST_STAGE_ABS_RAM_BASE + TK5_HIST_STAGE_ABS_RAM_OFF) = raw; /* .lst +0x0c/+0x12: b[0x4A70+124]=r0 → abs 0x4AEC */
        flag_r4 = 1u;                                               /* .lst +0x16: r4 = 1 */
    }

    /* +0x22..+0x26: r0=sp+12 / r1=sp+49 / r2=1 — frame-relative arg setup, not modeled on host. */
    tk5_hist_flag13_call_a(); /* .lst +0x28 → VA 0x1E0F07C = FUN_01e0f07c (size 86); next-insn PC-relative AUTHORITATIVE; reused declare-only from 11588 sibling */
    if (flag_r4 != 0u) {                                            /* .lst +0x2c: if (r4 != 0) */
        tk5_history_stage_nibble_ok_branch();                       /* goto → body+0x142, outside Gate A = declare-only */
    } else {
        tk5_history_stage_nibble_tail_goto();                       /* tail-goto → VA 0x1E10B38, outside Gate A (≠11588 @0x1E10B3A) = declare-only */
    }
    return flag_r4; /* host-side readable form mirrors r4; stock ABI return not shown in .lst */
}

/* ---- Device-side readable draft: FUN_01e01ef2 @ 0x1E01EF2, Gate A stock_size=30.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e01ef2.lst
 * (nbytes=30 matches Gate A). units.json kind=asm / INCLUDE_ASM keep.
 * No flash/OTA/AE00. Helper lies outside Gate A → declare-only local extern
 * (power home owns tk5_pwr_rom_locked_byte_feed @0x1E01E62; do not #include that home).
 *
 * Helper VA next-insn AUTHORITATIVE (bare 2-byte call @+0xa, rel −156):
 *   printf $((0x1E01EF2+0xa+2-156)) → 0x1E01E62 ✓
 *
 * CFG per .lst (offsets are byte offsets into the 30-byte Gate A body):
 *   +0x00 74 01             [--sp] = {rets, r4}
 *   +0x02 04 08             r4 = r0
 *   +0x04 0a 28             if (r4 == 0) goto +0x1a   ; null → ret −2
 *   +0x06 20 98             r0 = r4 + 2               ; src = (uint8_t*)obj + 2
 *   +0x08 e1 71             r1 = 30                   ; len
 *   +0x0a b2 17             call −156 → VA 0x1E01E62  ; next=call_site+2 AUTHORITATIVE
 *   +0x0c 02 58             r2 = h[r4 + 0] (u)        ; halfword at obj
 *   +0x0e 01 08             r1 = r0                   ; helper ret
 *   +0x10 f0 07             r0 = −1
 *   +0x12 12 f2 01 10       if (r2 != r1) goto +0x18  ; mismatch → −1
 *   +0x16 00 70             r0 = 0                    ; match → 0
 *   +0x18 54 01             {pc, r4} = [sp++]
 *   +0x1a e0 07             r0 = −2                   ; null path
 *   +0x1c 54 01             {pc, r4} = [sp++]
 */
extern uint32_t tk5_hist_byte_feed_01e62(const uint8_t *src, uint32_t len); /* +0xa → VA 0x1E01E62, outside Gate A */

int32_t tk5_hist_half_cmp_01ef2(uint16_t *obj)
{
    uint32_t fed;

    if (obj == NULL) /* .lst +0x04: if (r4 == 0) → +0x1a */
        return -2;   /* .lst +0x1a: r0 = −2 */

    fed = tk5_hist_byte_feed_01e62((const uint8_t *)obj + 2, 30u); /* .lst +0x06..+0x0a → VA 0x1E01E62 */
    if ((uint32_t)obj[0] != fed) /* .lst +0x0c..+0x12: h[obj] vs helper ret */
        return -1;               /* .lst +0x10: r0 = −1 */
    return 0;                    /* .lst +0x16: r0 = 0 */
}

/* ---- Device-side readable draft: FUN_01e113b6 @ 0x1E113B6, Gate A stock_size=58.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e113b6.lst
 * (source=asm/FUN_01e113b6.s nbytes=58 stock_vma=0x1E113B6; report: identical 58/58,
 * match_pct=100.0). units.json NOT flipped; INCLUDE_ASM keep. No flash/OTA/AE00.
 * Three ROM `97 f3` sites — resolve as 0x1E00000+listing_tag (NOT app next-insn);
 * different tags → separate declare-only symbols. Both bare gotos outside Gate A.
 *
 * Helper VA AUTHORITATIVE (ROM tags from .lst angle; gotos next-insn):
 *   +0x18 97 f3 tag 2f5b3a → ROM VA 0x20F5B3A (=0x1E00000+0x2F5B3A)
 *   +0x24 97 f3 tag 2f5b42 → ROM VA 0x20F5B42 (=0x1E00000+0x2F5B42) ≠
 *   +0x2a 97 f3 tag 2f5b46 → ROM VA 0x20F5B46 (=0x1E00000+0x2F5B46) ≠
 *   +0x34 bare goto → printf $((0x1E113B6+0x34+2+0x54A)) → 0x1E11936 (ok tail)
 *   +0x38 bare goto → printf $((0x1E113B6+0x38+2+0x72)) → 0x1E11462 (fail tail)
 *
 * CFG per .lst (offsets are byte offsets into the 58-byte Gate A body):
 *   +0x00 00 f9 04 90       r0 = b[r9+4] (u)           ; magic byte0
 *   +0x04 70 e4 17 10       if (r0 != 71) goto +0x36   ; ≠'G' → fail
 *   +0x08 00 f9 05 90       r0 = b[r9+5] (u)           ; magic byte1
 *   +0x0c 00 e5 13 10       if (r0 != 80) goto +0x36   ; ≠'P' → fail
 *   +0x10 a4 a6             r4 = sp + 106              ; 32-byte stack buf
 *   +0x12 01 70             r1 = 0                     ; fill
 *   +0x14 02 72             r2 = 32                    ; n
 *   +0x16 40 08             r0 = r4
 *   +0x18 97 f3 → ROM 0x20F5B3A                        ; clear buf (dst,0,32)
 *   +0x1c c1 ff fd 76 e3 01 r1 = 0x1E376FC             ; abs lit
 *   +0x22 40 08             r0 = r4
 *   +0x24 97 f3 → ROM 0x20F5B42                        ; (dst, lit) ≠ rom1
 *   +0x28 40 08             r0 = r4
 *   +0x2a 97 f3 → ROM 0x20F5B46                        ; (dst) ≠ rom1/rom2
 *   +0x2e 10 80             r0 += 1
 *   +0x30 22 04             r2 = r0.l (u)              ; low16 for ok tail
 *   +0x32 c0 a0             r0 = sp + 12               ; frame arg (not modeled)
 *   +0x34 a5 1a             goto → VA 0x1E11936        ; ok tail, outside Gate A
 *   +0x36 e0 7f             r0 = 254                   ; fail path join
 *   +0x38 39 18             goto → VA 0x1E11462        ; fail tail, outside Gate A
 */
#define TK5_HIST_GP_MAGIC0_OFF 4u /* b[r9+4], .lst +0x00; expect 71='G' */
#define TK5_HIST_GP_MAGIC1_OFF 5u /* b[r9+5], .lst +0x08; expect 80='P' */
#define TK5_HIST_GP_MAGIC0     71u
#define TK5_HIST_GP_MAGIC1     80u
#define TK5_HIST_GP_BUF_N      32u
#define TK5_HIST_GP_LIT_ABS    0x1E376FCu /* r1 lit @+0x1c */
#define TK5_HIST_GP_FAIL_CODE  254u

/* Declare-only — three distinct ROM tags (≠ each other); tails outside Gate A. */
extern void tk5_hist_rom_20f5b3a(uint8_t *dst, uint32_t fill, uint32_t n); /* +0x18 → 0x20F5B3A */
extern void tk5_hist_rom_20f5b42(uint8_t *dst, const void *lit);           /* +0x24 → 0x20F5B42 ≠ */
extern uint32_t tk5_hist_rom_20f5b46(uint8_t *dst);                        /* +0x2a → 0x20F5B46 ≠; ret in r0 */
extern void tk5_history_gp_ok_tail(void);   /* +0x34 → VA 0x1E11936 */
extern void tk5_history_gp_fail_tail(void); /* +0x38 → VA 0x1E11462; r0=254 live */

uint32_t tk5_history_gp_magic_buf(volatile uint8_t *src_r9)
{
    uint8_t buf[TK5_HIST_GP_BUF_N]; /* models r4 = sp+106, .lst +0x10 */
    uint32_t r0;

    if (src_r9[TK5_HIST_GP_MAGIC0_OFF] != TK5_HIST_GP_MAGIC0 || /* .lst +0x00/+0x04 */
        src_r9[TK5_HIST_GP_MAGIC1_OFF] != TK5_HIST_GP_MAGIC1) { /* .lst +0x08/+0x0c */
        r0 = TK5_HIST_GP_FAIL_CODE; /* .lst +0x36: r0 = 254 */
        tk5_history_gp_fail_tail(); /* .lst +0x38 → VA 0x1E11462 */
        return r0;
    }

    tk5_hist_rom_20f5b3a(buf, 0u, TK5_HIST_GP_BUF_N); /* .lst +0x12..+0x18 → ROM 0x20F5B3A */
    tk5_hist_rom_20f5b42(buf, (const void *)(uintptr_t)TK5_HIST_GP_LIT_ABS); /* .lst +0x1c..+0x24 → 0x20F5B42 */
    r0 = tk5_hist_rom_20f5b46(buf); /* .lst +0x28..+0x2a → 0x20F5B46 */
    r0 += 1u;                       /* .lst +0x2e */
    /* +0x30 r2=r0.l; +0x32 r0=sp+12 — frame-relative ok-tail args, not modeled on host. */
    tk5_history_gp_ok_tail();       /* .lst +0x34 → VA 0x1E11936 */
    return r0;
}

/* ---- Device-side readable draft: FUN_01e1024c @ 0x1E1024C, Gate A stock_size=24.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e1024c.lst
 * (source=asm/FUN_01e1024c.s nbytes=24 stock_vma=0x1E1024C; report: identical 24/24,
 * match_pct=100.0). units.json NOT flipped; INCLUDE_ASM keep. No flash/OTA/AE00.
 * Zero-call fully-inline; closed with rts @+0x16. No helpers.
 *
 * CFG per .lst (byte offsets into the 24-byte Gate A body):
 *   +0x00 12 60             r2 = b[r0+1] (u)
 *   +0x02 01 60             r1 = b[r0+0] (u)
 *   +0x04 23 60             r3 = b[r0+2] (u)
 *   +0x06 30 60             r0 = b[r0+3] (u)
 *   +0x08 c8 fd 40 12       r1 <= insert(r2, p:8,  l:8)
 *   +0x0c c8 fd 80 13       r1 <= insert(r3, p:16, l:8)
 *   +0x10 c8 fd c0 10       r1 <= insert(r0, p:24, l:8)
 *   +0x14 10 08             r0 = r1
 *   +0x16 20 00             rts
 *
 * Arity re-derived: r0 = const uint8_t *obj at entry; return uint32_t in r0.
 * Pack order: b0 | b1<<8 | b2<<16 | b3<<24 (host LE).
 */
uint32_t tk5_history_be_pack_1024c(const uint8_t *obj)
{
    /* .lst +0x00..+0x10: load b[0..3] then insert at p8/p16/p24 into r1; +0x14 r0=r1. */
    return (uint32_t)obj[0]
         | ((uint32_t)obj[1] << 8)
         | ((uint32_t)obj[2] << 16)
         | ((uint32_t)obj[3] << 24);
}

/* ---- Device-side readable draft: FUN_01e153a0 @ 0x1E153A0, Gate A stock_size=22.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e153a0.lst
 * (source=asm/FUN_01e153a0.s nbytes=22 stock_vma=0x1E153A0; report: identical 22/22,
 * match_pct=100.0). units.json NOT flipped; INCLUDE_ASM keep. No flash/OTA/AE00.
 * Zero-call fully-inline; closed with rts @+0x14. No helpers.
 *
 * CFG per .lst (byte offsets into the 22-byte Gate A body):
 *   +0x00 12 e0 08 b0       ifs (r2 < 1) goto +0x14 (early rts)
 *   +0x04 f2 8f             r2 += -1
 *   +0x06 83 f9 01 00       r3 = b[r0 ++= 1] (u)   — loop head
 *   +0x0a 13 fa 00 12       b[r1+r2] = r3
 *   +0x0e f2 8f             r2 += -1
 *   +0x10 f2 ef f9 1f       if (r2 != -1) goto +0x06
 *   +0x14 20 00             rts
 *
 * Arity re-derived: r0=src, r1=dst, r2=n (initial length). Writes dst[n-1]=src[0],
 * …, dst[0]=src[n-1] (source advances; dest index descends). Signed ifs (r2<1).
 */
void tk5_history_rev_copy_153a0(uint8_t *src, uint8_t *dst, uint32_t n)
{
    if ((int32_t)n < 1)                                   /* .lst +0x00: ifs (r2 < 1) → rts */
        return;
    n += (uint32_t)-1;                                    /* .lst +0x04: r2 += -1 → start at n-1 */
    do {
        dst[n] = *src++;                                  /* .lst +0x06/+0x0a: r3=*src++; dst[r2]=r3 */
        n += (uint32_t)-1;                                /* .lst +0x0e: r2 += -1 */
    } while (n != (uint32_t)-1);                          /* .lst +0x10: if (r2 != -1) goto +0x06 */
}

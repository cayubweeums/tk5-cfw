/* NON_MATCHING — ROM btctrler post FUN_01e2c338 op map (stock 1.20).
 * Evidence: q32s-out/BTCTRLER-POST.md + ADVT/CUS_ADVT call sites.
 * Gate A keeps MATCHING asm for callers; this header is readable glue only.
 * Switch-arm evidence: q32s-out/wave5-decomp.txt (FUN_01e2c338 body text,
 * arg-semantics use only — census MATCHING size=162 per all-fns.txt line 200).
 *
 * Cite-only deepening (2026-12-14):
 * - Ops 1/2 callers → advt_fw.h (CUS-ADVT-FINDINGS; PROMOTE 24).
 * - Op 0xb LIVE TX → rcsp_ota FUN_01e01056 (WAVE4:28; PROMOTE 31).
 * - ERR_BIND 0xffffff9e shared with FUN_01e01056 nibble-full early-out.
 * - ROM bodies stay wave5 MATCHING declare-only (BTCTRLER-CITE-DEEPENING.md).
 * Follow-on (2026-12-14, frame-c6-absorb / local-c6): all 31 .c companions under src/ycbt
 * now Cite-only; smoke ELF ≠ flash; packer-valid upgrade29/30 LIVE; custom_flash 100%
 * (q32s-out/frame-c6-absorb-20261214.md; matching/link-smoke/BOOT-PATH.md).
 */
#ifndef TK5_BTCTRLER_FW_H
#define TK5_BTCTRLER_FW_H

#include <stdint.h>

/* uint32_t FUN_01e2c338(uint32_t op, int argc, ...); — declared in rom_sdk.h */

enum tk5_btctrler_op {
    TK5_BT_OP_ADV_TOGGLE = 1,   /* ADVT/CUS_ADVT: (1,1,0) then (1,1,1); default-arm queue post.
                                 * Caller cites: src/ycbt/advt_fw.h (FUN_01e07c80/FUN_01e07cd6
                                 * soft-timer cbs, 60s period TK5_ADVT_PERIOD_MS);
                                 * q32s-out/CUS-ADVT-FINDINGS.md:29 call site 0x1e07cf0. */
    TK5_BT_OP_ADV_PARAM = 2,    /* (2,3,interval,0,7) — 0x640 or 800 seen; default-arm queue post.
                                 * Cites: advt_fw.h TK5_ADV_INTERVAL_RAW=0x640 (arg at CUS_ADVT
                                 * 0x1e07d0c, units ROM); ADV-DARK-FINDINGS.md:25 bring-up
                                 * (2,3,800,0,7); CUS-ADVT-FINDINGS.md:30. */
    TK5_BT_OP_STACK_3 = 3,      /* wave5 switch: argc-check (≤0x1f else ERR_RANGE) then
                                 * default-arm queue post; caller form (3,2,a,b) — wave72-force.txt:181 */
    TK5_BT_OP_STACK_4 = 4,      /* same arm as op 3 (case 3/4 fallthrough) — wave72-force.txt:182 */
    TK5_BT_OP_NOTIFY_AUX = 5,   /* opcode path FUN_01e0c76a: (5,1,uRam0000429e) when
                                 * state==3 && _DAT_000042a0==2 — wave63-force.txt:399 */
    TK5_BT_OP_STACK_7 = 7,      /* wave5 switch: FUN_01e2c22a(lo,hi,lo2,hi2) set-param path */
    TK5_BT_OP_STATE_Q = 9,      /* wave5 switch: FUN_01e2c208() + FUN_01e2c070(0,0), result stored */
    TK5_BT_OP_DATA_POST = 10,   /* larger BLE/data posts; InsnWindow-confirmed call shape
                                 * (op=0xa,argc=4,sub,src,len,flags): insn-sport-0502a.txt:
                                 * 01e0938a (sub 0xc) and insn-sport-0502b.txt: 01e09c1c
                                 * (sub 0x11); wave28-force.txt:191/248 */
    TK5_BT_OP_OTA_TX = 0xb,     /* LIVE OTA TX chunk: FUN_01e01056 (rcsp_ota_fw.h) posts
                                 * (0xb,2,_DAT_00003ed8 + nib*8) while the nibble counter
                                 * allows; default-arm queue post. Cites: WAVE4-FINDINGS.md:28;
                                 * q32s-out/wave4-decomp.txt FUN_01e01056 body; PROMOTE row 31 /
                                 * OTA-HDR-CITE-DEEPENING.md. Body stays MATCHING asm — cite only. */
    TK5_BT_OP_STACK_E = 0xe,    /* wave5 switch: no-op arm inside switch; special epilogue —
                                 * after unlock, FUN_01e2c308(puStack_38) runs (param==0xe check) */
    TK5_BT_OP_SET_PARAM = 0x18, /* wave5 switch: FUN_01e2c22a(0xfff0,...); caller form
                                 * FUN_01e2c338(0x18,3,0,0,0) — ADV-DARK-FINDINGS.md:102 */
    TK5_BT_OP_SLOT_SCAN = 0x19, /* wave5 switch: scans _DAT_00002350 slot table @+0x60 (8 slots),
                                 * patches low/high bits + state byte at idx*4+0x62 */
    TK5_BT_OP_CTRL_A = 0x1a,    /* wave5 switch: FUN_01e2c0fe(...) enable-ish tail call */
    TK5_BT_OP_STACK_1C = 0x1c,  /* wave5 switch: FUN_01e2c070(idx,0,flag=0) query, result stored */
    TK5_BT_OP_UNBIND = 0x1d,    /* (0x1d,1,2) teardown after lock-release — wave100-force.txt:90,
                                 * wave104-force.txt:158; also (0x1d,2,1,param_1) — wave117-force.txt:443 */
    TK5_BT_OP_STACK_20 = 0x20,  /* wave5 switch: slot clear/free via FUN_01e33b80; op==2 also
                                 * drops _DAT_00002354 binding */
    TK5_BT_OP_BIND = 0x21,      /* wave5 switch: binds/unbinds _DAT_00002354; >0x24 → FUN_01e33b00
                                 * (rebind), else early-out ERR_BIND */
    TK5_BT_OP_CTRL_B = 0x22,    /* wave5 switch: FUN_01e2c0fe(...,flag=1) — same tail as op 0x1a
                                 * with enable flag (declare-only; no product caller found yet) */
    TK5_BT_OP_STATE_Q1 = 0x23   /* wave5 switch: FUN_01e2c070(idx,0,flag=1) — query variant
                                 * (declare-only; no product caller found yet) */
};

/* Early-out codes from wave5 decomp text (not errno). ABI section of
 * q32s-out/BTCTRLER-POST.md; all five observed in ROM bodies that stay MATCHING
 * asm — macros are cite-only labels, no re-implementation. */
#define TK5_BT_ERR_NO_CTX   ((uint32_t)0xffffffa2u) /* DAT_00002468==0 pre-check */
#define TK5_BT_ERR_ARGC     ((uint32_t)0xffffff9du) /* argc>5 guard */
#define TK5_BT_ERR_QUEUE    ((uint32_t)0xffffff9cu) /* queue depth fail after lock */
#define TK5_BT_ERR_RANGE    ((uint32_t)0xffffffa1u) /* op 3/4 arm: arg >0x1f rejected */
#define TK5_BT_ERR_BIND     ((uint32_t)0xffffff9eu) /* op 0x21 arm: bind target invalid/unbound;
                                                     * same code on FUN_01e01056 nibble-full TX
                                                     * path (wave4-decomp.txt) — shared early-out. */

/* Arg-pack shape (wave5-decomp.txt body): pack = argc<<16 | op, then the
 * argc trailing args are copied to stack slots and dispatched by switch(op).
 * Default arm (incl. ops 1/2/0xb/0x1d) posts via FUN_01e33b18(0x23c0,&pack,len*4).
 */
#define TK5_BT_ARGC_MAX     5

/* ROM/app.bin callees owned by the switch arms above — declare-only here;
 * bodies are MATCHING asm (sizes from q32s-out/all-fns.txt / all-fns-ge1.txt),
 * not re-implemented. */
#ifdef __cplusplus
extern "C" {
#endif
void    FUN_01e2c208(void);                                  /* all-fns-ge1.txt:790 size=34 */
uint32_t FUN_01e2c070(uint32_t a, uint32_t b, uint32_t c);   /* all-fns.txt:232 size=142 */
uint32_t FUN_01e2c0fe(uint32_t a, uint16_t b, uint32_t c, uint32_t d, uint8_t e, uint32_t f); /* all-fns.txt:102 size=266 */
void    FUN_01e2c22a(uint16_t lo, uint32_t hi, uint16_t lo2, uint16_t hi2);                    /* all-fns.txt:175 size=178 */
uint32_t FUN_01e33b18(uint32_t ctx, void *pack, uint32_t len_bytes);                           /* all-fns.txt:329 size=102 */
uint32_t FUN_01e2c308(void *arg);                                                              /* all-fns.txt:641 size=48 */
void    FUN_01e33b00(void *slot, uint32_t n);                                                  /* all-fns-ge1.txt:948 size=24 */
void    FUN_01e33b80(void *slot);                                                              /* all-fns-ge1.txt:879 size=28 */
/* Device-side NON_MATCHING draft of FUN_01e2c2ec (Gate A stock_size=18 @ 0x1E2C2EC
 * AUTHORITATIVE) — singly-linked list unlink: walk from start looking for node,
 * splice via [prev]=[node]. Zero-call fully-inline (rts @+0x10).
 * Arity void(void *start, void *node) from .lst r0/r1. INCLUDE_ASM keep. */
void tk5_bt_list_unlink_c2ec(void *start, void *node);

#ifdef __cplusplus
}
#endif

#endif
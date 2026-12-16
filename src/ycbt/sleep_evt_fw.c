/* NON_MATCHING — JT map + trampoline draft for FUN_01e04fb2 (Gate A 22B).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e04fb2.s
 * (kind=asm, INCLUDE_ASM). Table halfwords live in asm/FUN_01e04fc8.s (24B data).
 * Do NOT flip units.json. Poison 0x1e22a78–0x1e23b2e untouched.
 *
 * Cite-only deepening (2026-12-14):
 * - STAGE_END=6 matches sleep_fsm_poison_fw.h; Nap wire 0xF5 is 8B session (≠ F1–F4 form).
 * - Poison VA band 0x1e22a78–0x1e23b2e: InsnWindow only — do not ForceDecomp.
 * - Phase1 promote: q32s-out/phase1-fun01e04fb2-promote-20261214.md
 */
#include "sleep_evt_fw.h"

extern void tk5_sleep_evt_null_log(uint32_t evt_id); /* "sleep_evt_handler null evt_id=%d" */

const tk5_sleep_evt_t TK5_SLEEP_EVT_TABLE[TK5_SLEEP_EVT_COUNT] = {
    { 0,  0,                0x01e04fe0u, "Start" },
    { 1,  TK5_STAGE_LIGHT,  0x01e05068u, "LIGHT" },
    { 2,  TK5_STAGE_DEEP,   0x01e0515cu, "DEEP" },
    { 3,  TK5_STAGE_WAKE,   0x01e0523au, "Awake" },
    { 4,  0,                0,           "null" }, /* JT null */
    { 5,  TK5_STAGE_REM,    0x01e052eau, "REM" },
    { 6,  TK5_STAGE_WAKE,   0x01e053deu, "AWAKE" },
    { 7,  0,                0x01e054c6u, "Nap" },
    { 8,  0,                0,           "null" }, /* JT null */
    { 9,  0,                0x01e05540u, "helper" },
    { 10, 0,                0x01e05566u, "wear_state" },
    { 11, 0,                0x01e05580u, "status" },
};

const tk5_sleep_evt_t *tk5_sleep_evt_lookup(uint8_t evt_id)
{
    if (evt_id >= TK5_SLEEP_EVT_COUNT)
        return 0;
    return &TK5_SLEEP_EVT_TABLE[evt_id];
}

uint8_t tk5_sleep_evt_to_stage(uint8_t evt_id)
{
    const tk5_sleep_evt_t *e = tk5_sleep_evt_lookup(evt_id);

    return e ? e->stage : 0;
}

/*
 * Readable stand-in for FUN_01e04fb2 (.lst Gate A 22B):
 *   r4=r0; evt=[r4+0]; if (evt>11) null; else tbh table@0x1E04FC8.
 * Stock uses tbh halfword offsets — we keep handler_va cites only.
 */
uint32_t tk5_sleep_evt_dispatch(void *ctx)
{
    uint32_t evt;

    if (!ctx)
        return 0;
    evt = *(uint32_t *)ctx; /* .lst 0x6: r1 = [r4+0] */
    if (evt >= TK5_SLEEP_EVT_COUNT) { /* .lst 0x8: if (r1 > 11) */
        tk5_sleep_evt_null_log(evt);
        return 0;
    }
    /* Stock: r0 = evt<<1; tbh [table+r0]. Readable path: table lookup only. */
    (void)TK5_SLEEP_EVT_TABLE[evt].handler_va;
    return evt;
}

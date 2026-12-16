/* NON_MATCHING — readable C draft of FUN_01e0523a (sleep evt_id=3 awake/prox).
 *
 * Gate B note: documentation-grade ONLY. Stock owner remains asm/FUN_01e0523a.s
 * (kind=asm, note=INCLUDE_ASM, units.json stock_size=208). Do NOT flip units.json
 * until matching_report proves identical. tk5_-prefixed — no link collision.
 *
 * Role (SLEEP-EVT-HANDLERS): Awake + "Sleep prox %s" / discard "too short" / sync config.
 * NOT the AWAKE form writer (that is FUN_01e053de / evt_id=6).
 * CFG: q32s-out/matching/disasm/FUN_01e0523a.lst. Poison 0x1e22a78–0x1e23b2e untouched.
 */
#include <stdint.h>

#define TK5_DAY_SECONDS      86400u /* .lst 0x66 */
#define TK5_TZ_OFFSET_SEC   28800u /* .lst 0x70: r0 += -28800 after % 86400 */
#define TK5_PROX_THRESH       674u /* .lst 0x78: if (r1 > 674) discard path */
#define TK5_TOO_SHORT_DELTA   660u /* .lst 0x7e */
#define TK5_TOO_SHORT_CAP   64139u /* .lst 0x82 fa8a */
#define TK5_MIN_SECONDS        60u /* .lst 0x8c */

/* Opaque stock helpers (declare-only). */
extern void     tk5_window_or_unpack(uint32_t va, uint8_t *out); /* .lst 0xe / 0xbc */
extern void     tk5_fmt_log_var(uint32_t lit, ...);             /* .lst 0x36 / 0xaa */
extern void     tk5_fmt_log3(uint32_t lit, uint32_t a, uint32_t b, uint32_t c); /* .lst 0x46 */
extern void     tk5_sync_config_or_tail(uint32_t sess_off);     /* .lst 0x62 */

typedef struct {
    uint8_t  pad[0x314];
    uint32_t seg_bank_off; /* +0x314 / [r9+788] guard .lst 0x0 */
} tk5_sleep_session_cite_prox;

/* Readable skeleton: prox window → too-short discard vs sync-config path. */
uint32_t tk5_sleep_awake_prox(tk5_sleep_session_cite_prox *sess,
                              uint32_t rec_base /* r4 */)
{
    uint8_t win[8];

    if (sess->seg_bank_off == 0u) /* .lst 0x0-0x4 */
        return 0u;

    tk5_window_or_unpack(*(uint32_t *)(uintptr_t)(rec_base + 8u), win); /* .lst 0x8-0xe */

    /* Literals 0x1E36800 / 0x1E36824 — "Sleep prox…" family (.lst 0x2e / 0x3a) */
    tk5_fmt_log_var(0x1e36800u, (unsigned)win[0], (unsigned)win[1], (unsigned)win[2],
                    (unsigned)win[3], (unsigned)win[4], (unsigned)win[5]);
    tk5_fmt_log3(0x1e36824u, win[3], win[4], win[5]);

    /* Bookkeeping into session +0x320 region (.lst 0x4c-0x5e) — cite-only shape. */
    uint32_t t = *(uint32_t *)(uintptr_t)(rec_base + 8u);
    uint32_t day_mod = t % TK5_DAY_SECONDS;
    uint32_t local   = day_mod + (uint32_t)(-(int32_t)TK5_TZ_OFFSET_SEC); /* .lst 0x70 */
    uint32_t prox_q  = local >> 6; /* .lst 0x74 */

    if (prox_q > TK5_PROX_THRESH) { /* .lst 0x78 */
        /* discard / "too short" family — literals 0x1E368A8 (.lst 0xa4) */
        tk5_fmt_log_var(0x1e368a8u);
        return 0u;
    }

    uint32_t delta = t - /* prior total cite */ 0u; /* .lst 0x76 r0 = r4 - r5 */
    if ((int32_t)(delta - TK5_TOO_SHORT_DELTA) <= (int32_t)TK5_TOO_SHORT_CAP) {
        /* continue sync path */
    }

    /* minutes path + sync-config call (.lst 0x8c-0x9e / 0x62) */
    (void)(delta / TK5_MIN_SECONDS);
    tk5_fmt_log3(0x1e3683au, 0u, 0u, 0u);
    tk5_sync_config_or_tail(0x320u);
    return 1u;
}

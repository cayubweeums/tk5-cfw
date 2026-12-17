/* Sleep subsystem: stage enum, 12B on-disk form records (F1..F4),
 * 8B wire segments (including Nap F5), and mid-sleep "S:%u" USERLOG formatter.
 *
 * Verified against stock 1.20 disassembly:
 *   - 12B form writer: fn_01e043c2 (magic 0x55AA1234 + tag + u32 LE ts + u24 LE dur)
 *   - 12B form scanner: fn_01e04db2 (tags 0xF1..0xF4; max 341 records; max 50 segs)
 *   - 8B Nap wire segment writer: .L_01e054f2 (0xF5 + u32 LE ts + u24 LE dur)
 *   - Mid-sleep USERLOG mirror: tools/patch_intent_midsleep.py ("S:%u" for stages 2..6)
 */
#ifndef TK5_SLEEP_H
#define TK5_SLEEP_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_SLEEP_FORM_MAGIC     0x55AA1234u
#define TK5_SLEEP_FORM_REC_SIZE  12u
#define TK5_SLEEP_SEG_REC_SIZE   8u
#define TK5_SLEEP_FORM_MAX_RECS  0x155u /* 341 records */
#define TK5_SLEEP_SEG_MAX_RECS   50u
#define TK5_SLEEP_DUR_U24_MAX    0x00FFFFFFu

/* On-disk 12B form record tags (0xF1..0xF4). */
#define TK5_SLEEP_FORM_TAG_DEEP  0xF1u
#define TK5_SLEEP_FORM_TAG_LIGHT 0xF2u
#define TK5_SLEEP_FORM_TAG_REM   0xF3u
#define TK5_SLEEP_FORM_TAG_AWAKE 0xF4u

/* Nap wire stage byte (8B segment only — NOT a 12B form tag). */
#define TK5_SLEEP_WIRE_STAGE_NAP 0xF5u

/* Live sleep FSM stage values (offset +0xEB in sleep context). */
typedef enum {
    TK5_SLEEP_STAGE_NONE  = 0u,
    TK5_SLEEP_STAGE_LIGHT = 2u,
    TK5_SLEEP_STAGE_DEEP  = 3u,
    TK5_SLEEP_STAGE_REM   = 4u,
    TK5_SLEEP_STAGE_WAKE  = 5u,
    TK5_SLEEP_STAGE_END   = 6u
} tk5_sleep_stage_t;

/* Decoded 12B on-disk form record or 8B wire segment. */
typedef struct {
    uint8_t  tag;        /* 0xF1..0xF4 for form records; 0xF1..0xF5 for wire segments */
    uint32_t start_ts;   /* 32-bit LE timestamp */
    uint32_t duration_s; /* 24-bit LE duration in seconds (0..0xFFFFFF) */
} tk5_sleep_form_record_t;

/* High-level sleep session summary context (Phase 2/3 domain struct). */
typedef struct {
    uint8_t  live_stage;
    uint8_t  wear_abandon;
    uint16_t form_count;
    uint32_t seg_count;
    uint32_t deep_sec;
    uint32_t light_sec;
    uint32_t rem_sec;
    uint32_t awake_sec;
    uint32_t nap_sec;
} tk5_sleep_ctx_t;

/* Tag <-> stage conversions. Nap 0xF5 is NOT a form tag (maps to STAGE_NONE). */
int     tk5_sleep_is_valid_form_tag(uint8_t tag);
uint8_t tk5_sleep_form_tag_to_stage(uint8_t tag);
uint8_t tk5_sleep_stage_to_form_tag(uint8_t stage);

/* 12-byte on-disk form record pack / unpack.
 * pack returns 12 on success or negative on invalid args/tag/duration.
 * unpack returns 0 on success or negative on bad magic/tag/args. */
int tk5_sleep_form_pack(uint8_t out[TK5_SLEEP_FORM_REC_SIZE],
                        const tk5_sleep_form_record_t *rec);
int tk5_sleep_form_unpack(const uint8_t in[TK5_SLEEP_FORM_REC_SIZE],
                          tk5_sleep_form_record_t *out);

/* 8-byte wire segment pack / unpack (tags 0xF1..0xF5) and Nap (0xF5) helper.
 * pack returns 8 on success or negative on error; unpack returns 0 or negative. */
int tk5_sleep_seg_pack(uint8_t out[TK5_SLEEP_SEG_REC_SIZE],
                       uint8_t wire_tag, uint32_t start_ts, uint32_t duration_s);
int tk5_sleep_seg_unpack(const uint8_t in[TK5_SLEEP_SEG_REC_SIZE],
                         tk5_sleep_form_record_t *out);
int tk5_sleep_nap_seg_pack(uint8_t out[TK5_SLEEP_SEG_REC_SIZE],
                           uint32_t start_ts, uint32_t duration_s);

/* Mid-sleep USERLOG mirror ("S:%u") for live stages 2..6 (freestanding, no snprintf).
 * Returns 3 (chars written excluding NUL) for stages 2..6, 0 if stage is outside 2..6,
 * or -1 if out is NULL or out_cap < 4. */
int tk5_sleep_is_midsleep_stage(uint8_t stage);
int tk5_sleep_format_midsleep_log(uint8_t stage, char *out, size_t out_cap);

/* Algo registry (soft algo_fw.h) — host-safe bits only. */
#define TK5_ALGO_EVT_STEPS      7u
#define TK5_ALGO_EVT_SLEEP      8u
#define TK5_ALGO_EVT_BLE_FRAME  0x12u
#define TK5_ALGO_EVT_ACT_STATE  0x14u
#define TK5_ALGO_EVT_IMU_ID     0x1eu
#define TK5_ALGO_MASK_SLEEP     0x2u
#define TK5_ALGO_MASK_BLE       0x400u
#define TK5_ALGO_SLOT_MAX       16u

uint32_t tk5_algo_tick_cache(uint32_t cached, uint32_t sample);
int      tk5_algo_evt_known(uint32_t cls);
uint32_t tk5_algo_enable_bits(uint32_t current, uint32_t mask);
uint32_t tk5_algo_disable_bits(uint32_t current, uint32_t mask);
int      tk5_algo_slot_valid(uint32_t slot);

#ifdef __cplusplus
}
#endif

#endif /* TK5_SLEEP_H */

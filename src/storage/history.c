/* Host-safe history stream / ftype map (Slice 3.4).
 *
 * Soft: src/ycbt/stream_pump_fw.c + history_fw.c. No FatFS / no tip REPLACE.
 */
#include <stddef.h>

#include "tk5/storage.h"

typedef struct {
    uint16_t ftype;
    uint8_t stream_id;
    uint8_t record_b; /* 0 = variable */
    const char *name;
} tk5_hist_row_t;

static const tk5_hist_row_t k_rows[] = {
    {TK5_HIST_FTYPE_SPORT, TK5_STREAM_SPORT, TK5_HIST_SPORT_REC, "SPORT"},
    {TK5_HIST_FTYPE_SLEEP, TK5_STREAM_SLEEP, 0u, "SLEEP"},
    {TK5_HIST_FTYPE_HEART, TK5_STREAM_HEART, TK5_HIST_HEART_REC, "HEART"},
    {TK5_HIST_FTYPE_BLOOD, TK5_STREAM_BLOOD, TK5_HIST_BLOOD_REC, "BLOOD"},
    {TK5_HIST_FTYPE_ALL, TK5_STREAM_ALL, TK5_HIST_ALL_REC, "ALL"},
    {TK5_HIST_FTYPE_BODY, TK5_STREAM_BODY, TK5_HIST_BODY_REC, "BODY"},
};

uint16_t tk5_stream_record_bytes(uint8_t stream_id)
{
    size_t i;

    for (i = 0; i < sizeof(k_rows) / sizeof(k_rows[0]); i++) {
        if (k_rows[i].stream_id == stream_id)
            return k_rows[i].record_b;
    }
    return 0u;
}

const char *tk5_stream_name(uint8_t stream_id)
{
    size_t i;

    for (i = 0; i < sizeof(k_rows) / sizeof(k_rows[0]); i++) {
        if (k_rows[i].stream_id == stream_id)
            return k_rows[i].name;
    }
    return NULL;
}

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

uint32_t tk5_orbit_day_total(uint32_t sport_bucket_sum, uint32_t all_steps_day)
{
    /* Orbit: max(SPORT bucket sum, ALL STEPS_DAY_TOTAL). */
    return (sport_bucket_sum > all_steps_day) ? sport_bucket_sum : all_steps_day;
}

int tk5_body_record_count(unsigned bytes)
{
    if ((bytes % TK5_HIST_BODY_REC) != 0u)
        return -1;
    return (int)(bytes / TK5_HIST_BODY_REC);
}

uint8_t tk5_hist_enable_norm(uint8_t raw)
{
    return (raw != 0u) ? 1u : 0u;
}

uint32_t tk5_hist_clear_bit13(uint32_t word)
{
    return word & ~((uint32_t)1u << 13);
}

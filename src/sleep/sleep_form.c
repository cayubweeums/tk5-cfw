/* Sleep form records (12B F1..F4), wire segments (8B F1..F5 including Nap),
 * stage <-> tag conversion, and freestanding mid-sleep "S:%u" formatter.
 *
 * Verified against stock 1.20 disassembly (fn_01e043c2, fn_01e04db2,
 * .L_01e054f2) and tools/patch_intent_midsleep.py.
 */
#include "tk5/sleep.h"

static void store_u32_le(uint8_t *dst, uint32_t v)
{
    dst[0] = (uint8_t)(v & 0xFFu);
    dst[1] = (uint8_t)((v >> 8) & 0xFFu);
    dst[2] = (uint8_t)((v >> 16) & 0xFFu);
    dst[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static uint32_t load_u32_le(const uint8_t *src)
{
    return (uint32_t)src[0]
         | ((uint32_t)src[1] << 8)
         | ((uint32_t)src[2] << 16)
         | ((uint32_t)src[3] << 24);
}

int tk5_sleep_is_valid_form_tag(uint8_t tag)
{
    return (tag >= TK5_SLEEP_FORM_TAG_DEEP && tag <= TK5_SLEEP_FORM_TAG_AWAKE)
               ? 1
               : 0;
}

uint8_t tk5_sleep_form_tag_to_stage(uint8_t tag)
{
    static const uint8_t k_tag_stage[4] = {
        (uint8_t)TK5_SLEEP_STAGE_DEEP,  /* 0xF1 */
        (uint8_t)TK5_SLEEP_STAGE_LIGHT, /* 0xF2 */
        (uint8_t)TK5_SLEEP_STAGE_REM,   /* 0xF3 */
        (uint8_t)TK5_SLEEP_STAGE_WAKE   /* 0xF4 */
    };
    if (!tk5_sleep_is_valid_form_tag(tag)) {
        return (uint8_t)TK5_SLEEP_STAGE_NONE;
    }
    return k_tag_stage[tag - TK5_SLEEP_FORM_TAG_DEEP];
}

uint8_t tk5_sleep_stage_to_form_tag(uint8_t stage)
{
    static const uint8_t k_stage_tag[4] = {
        (uint8_t)TK5_SLEEP_FORM_TAG_LIGHT, /* 2 */
        (uint8_t)TK5_SLEEP_FORM_TAG_DEEP,  /* 3 */
        (uint8_t)TK5_SLEEP_FORM_TAG_REM,   /* 4 */
        (uint8_t)TK5_SLEEP_FORM_TAG_AWAKE  /* 5 */
    };
    if (stage < (uint8_t)TK5_SLEEP_STAGE_LIGHT ||
        stage > (uint8_t)TK5_SLEEP_STAGE_WAKE) {
        return 0u;
    }
    return k_stage_tag[stage - (uint8_t)TK5_SLEEP_STAGE_LIGHT];
}

int tk5_sleep_seg_pack(uint8_t out[TK5_SLEEP_SEG_REC_SIZE],
                       uint8_t wire_tag, uint32_t start_ts, uint32_t duration_s)
{
    if (out == NULL) {
        return -1;
    }
    if (!tk5_sleep_is_valid_form_tag(wire_tag) &&
        wire_tag != TK5_SLEEP_WIRE_STAGE_NAP) {
        return -2;
    }
    if (duration_s > TK5_SLEEP_DUR_U24_MAX) {
        return -3;
    }

    out[0] = wire_tag;
    store_u32_le(out + 1, start_ts);
    out[5] = (uint8_t)(duration_s & 0xFFu);
    out[6] = (uint8_t)((duration_s >> 8) & 0xFFu);
    out[7] = (uint8_t)((duration_s >> 16) & 0xFFu);
    return (int)TK5_SLEEP_SEG_REC_SIZE;
}

int tk5_sleep_seg_unpack(const uint8_t in[TK5_SLEEP_SEG_REC_SIZE],
                         tk5_sleep_form_record_t *out)
{
    uint8_t tag;

    if (in == NULL || out == NULL) {
        return -1;
    }
    tag = in[0];
    if (!tk5_sleep_is_valid_form_tag(tag) &&
        tag != TK5_SLEEP_WIRE_STAGE_NAP) {
        return -2;
    }

    out->tag        = tag;
    out->start_ts   = load_u32_le(in + 1);
    out->duration_s = (uint32_t)in[5]
                    | ((uint32_t)in[6] << 8)
                    | ((uint32_t)in[7] << 16);
    return 0;
}

int tk5_sleep_form_pack(uint8_t out[TK5_SLEEP_FORM_REC_SIZE],
                        const tk5_sleep_form_record_t *rec)
{
    int rc;

    if (out == NULL || rec == NULL) {
        return -1;
    }
    if (!tk5_sleep_is_valid_form_tag(rec->tag)) {
        return -2;
    }
    rc = tk5_sleep_seg_pack(out + 4, rec->tag, rec->start_ts, rec->duration_s);
    if (rc < 0) {
        return rc;
    }
    store_u32_le(out, TK5_SLEEP_FORM_MAGIC);
    return (int)TK5_SLEEP_FORM_REC_SIZE;
}

int tk5_sleep_form_unpack(const uint8_t in[TK5_SLEEP_FORM_REC_SIZE],
                          tk5_sleep_form_record_t *out)
{
    if (in == NULL || out == NULL) {
        return -1;
    }
    if (load_u32_le(in) != TK5_SLEEP_FORM_MAGIC) {
        return -2;
    }
    if (!tk5_sleep_is_valid_form_tag(in[4])) {
        return -3;
    }
    return tk5_sleep_seg_unpack(in + 4, out);
}

int tk5_sleep_nap_seg_pack(uint8_t out[TK5_SLEEP_SEG_REC_SIZE],
                           uint32_t start_ts, uint32_t duration_s)
{
    return tk5_sleep_seg_pack(out, (uint8_t)TK5_SLEEP_WIRE_STAGE_NAP,
                              start_ts, duration_s);
}

int tk5_sleep_is_midsleep_stage(uint8_t stage)
{
    return (stage >= (uint8_t)TK5_SLEEP_STAGE_LIGHT &&
            stage <= (uint8_t)TK5_SLEEP_STAGE_END)
               ? 1
               : 0;
}

int tk5_sleep_format_midsleep_log(uint8_t stage, char *out, size_t out_cap)
{
    if (out == NULL || out_cap < 4u) {
        return -1;
    }
    if (!tk5_sleep_is_midsleep_stage(stage)) {
        return 0;
    }

    out[0] = 'S';
    out[1] = ':';
    out[2] = (char)('0' + stage);
    out[3] = '\0';
    return 3;
}

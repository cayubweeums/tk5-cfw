/* Storage & USERLOG ring-buffer geometry.
 *
 * Verified against stock 1.20 disassembly:
 *   - USERLOG append: fn_01e041a0 (64B stride, rotate at 0x80 -> 0x40, cap 0x3F)
 *   - USERLOG magic probe: fn_01e0a3a6 (magic 0x12345678, recovery if count >= 129)
 */
#ifndef TK5_STORAGE_H
#define TK5_STORAGE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_USERLOG_RECORD_SHIFT       6u
#define TK5_USERLOG_RECORD_BYTES       64u
#define TK5_USERLOG_ROTATE_AT          0x80u /* 128 records */
#define TK5_USERLOG_ROTATE_TO          0x40u /* 64 records retained */
#define TK5_USERLOG_PAYLOAD_MAX        0x3Fu /* 63 bytes + NUL terminator */
#define TK5_USERLOG_MAGIC              0x12345678u
#define TK5_USERLOG_ROTATE_HALF_BYTES  (TK5_USERLOG_ROTATE_TO * TK5_USERLOG_RECORD_BYTES)
#define TK5_USERLOG_ROTATE_CHUNK_BYTES 128u

typedef struct {
    uint32_t magic;
    uint32_t count;
} tk5_userlog_hdr_t;

typedef struct {
    uint32_t          file_handle;
    tk5_userlog_hdr_t hdr;
    uint8_t           mounted;
} tk5_fatfs_ctx_t;

/* History stream bank ids (FUN_01e1095e) + hi=5 ftypes. */
#define TK5_STREAM_SPORT       0x00u
#define TK5_STREAM_SLEEP       0x01u
#define TK5_STREAM_HEART       0x02u
#define TK5_STREAM_BLOOD       0x03u
#define TK5_STREAM_ALL         0x15u
#define TK5_STREAM_BODY        0x18u

#define TK5_HIST_FTYPE_SPORT   0x0502u
#define TK5_HIST_FTYPE_SLEEP   0x0504u
#define TK5_HIST_FTYPE_HEART   0x0506u
#define TK5_HIST_FTYPE_BLOOD   0x0508u
#define TK5_HIST_FTYPE_ALL     0x0509u
#define TK5_HIST_FTYPE_BODY    0x0533u

#define TK5_HIST_SPORT_REC     14u
#define TK5_HIST_HEART_REC     6u
#define TK5_HIST_BLOOD_REC     8u
#define TK5_HIST_ALL_REC       0x14u
#define TK5_HIST_BODY_REC      0x1cu

uint16_t    tk5_stream_record_bytes(uint8_t stream_id);
const char *tk5_stream_name(uint8_t stream_id);
const char *tk5_history_name(uint16_t ftype);
int         tk5_history_stream_id(uint16_t ftype); /* -1 if unknown */
uint32_t    tk5_orbit_day_total(uint32_t sport_bucket_sum, uint32_t all_steps_day);
int         tk5_body_record_count(unsigned bytes); /* bytes/28; -1 if not multiple */
uint8_t     tk5_hist_enable_norm(uint8_t raw);     /* hi5 cfg: nonzero → 1 */
uint32_t    tk5_hist_clear_bit13(uint32_t word);

/* Record byte offset in USERLOG file: index << 6 (64B records). */
uint32_t tk5_userlog_seek_off(uint32_t index);

/* Rotation predicates: rotate once count >= 0x80; post-rotate count is 0x40. */
int      tk5_userlog_needs_rotate(uint32_t count);
uint32_t tk5_userlog_after_rotate(void);

/* Payload length checks: max 0x3F (63) bytes before trailing NUL. */
int      tk5_userlog_payload_ok(uint32_t formatted_len);
uint32_t tk5_userlog_clamp_payload_len(uint32_t formatted_len);

/* Journal header validation: magic == 0x12345678 and count <= 0x80. */
int      tk5_userlog_magic_ok(uint32_t magic);
int      tk5_userlog_hdr_valid(const tk5_userlog_hdr_t *hdr);

/* Stock fn_01e343ac arithmetic: v - slot264 + slot260. */
uint32_t tk5_userlog_flash_remap(uint32_t v, uint32_t slot260, uint32_t slot264);

/* Stock fn_01e023ae: OR bit6 (device writes AC632N_MMIO_P11_SYS_1F88). */
uint8_t  tk5_userlog_or_flag64(uint8_t v);

/* Stock fn_01e34f22: write byte at *cursor_slot if lim==0 or cursor < lim. */
uint32_t tk5_userlog_buf_put(uint8_t **cursor_slot, uint32_t lim, uint8_t byte);

/* Stock fn_01e040ae host model: gate byte pass-through (0 = gated off). */
static inline uint8_t tk5_userlog_magic_gate_byte(uint8_t slot144)
{
    return slot144;
}

/* Stock fn_01e352e4 end pointer: dst + remain (before &local trampoline). */
static inline char *tk5_userlog_fmt_end(char *dst, int remain)
{
    return dst + remain;
}

#if !defined(TK5_HOST_TEST)
uint32_t fn_01e343ac(uint32_t v); /* REPLACE: g_ram_3cb0[+260]/[+264] */
void     fn_01e023ae(void);       /* REPLACE: *0x1A1F88 |= 64 */
void     fn_01e04c64(void);       /* REPLACE: alias → 023ae */
uint8_t  fn_01e040ae(void);       /* REPLACE: g_ram_3cb0[144] */
int      fn_01e352e4(char *dst, int remain, const char *fmt, void *ap);
uint32_t fn_01e34f22(uint8_t **cursor_slot, uint32_t lim, uint32_t byte);
uint32_t tk5_userlog_buf_put_34f22(uint8_t **cursor_slot, uint32_t lim,
                                  uint32_t byte); /* alias of fn_01e34f22 */
uint32_t fn_01e34f40(uint8_t **cursor_slot, uint32_t lim, const char *str,
                     int32_t width, uint32_t flags); /* REPLACE: padded put via 34f22 */
uint32_t fn_01e34fd0(uint8_t **cursor_slot, uint32_t lim, uint32_t value,
                     uint32_t base, uint32_t signed_en, int32_t width,
                     uint32_t flags, int32_t alpha_off); /* REPLACE: itoa via 34f22/34f40 */
#endif

#ifdef __cplusplus
}
#endif

#endif /* TK5_STORAGE_H */

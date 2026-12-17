/* USERLOG ring-buffer geometry — stock fn_01e041a0 / fn_01e0a3a6 parity.
 *
 * 64B fixed records (seek = index << 6), rotation at count >= 0x80 down to
 * 0x40 (retaining newest 64 records), max payload 0x3F (63B + NUL), header
 * magic 0x12345678 (valid count 0..0x80 inclusive; >= 129 triggers recovery).
 */
#include "tk5/storage.h"

#if defined(TK5_HOST_TEST)
/* Host-only geometry helpers — tip-dead; tip uses fn_* REPLACE bodies below. */
uint32_t tk5_userlog_seek_off(uint32_t index)
{
    return index << TK5_USERLOG_RECORD_SHIFT;
}

int tk5_userlog_needs_rotate(uint32_t count)
{
    return (count >= TK5_USERLOG_ROTATE_AT) ? 1 : 0;
}

uint32_t tk5_userlog_after_rotate(void)
{
    return TK5_USERLOG_ROTATE_TO;
}

int tk5_userlog_payload_ok(uint32_t formatted_len)
{
    return (formatted_len <= TK5_USERLOG_PAYLOAD_MAX) ? 1 : 0;
}

uint32_t tk5_userlog_clamp_payload_len(uint32_t formatted_len)
{
    if (formatted_len > TK5_USERLOG_PAYLOAD_MAX) {
        return TK5_USERLOG_PAYLOAD_MAX;
    }
    return formatted_len;
}

int tk5_userlog_magic_ok(uint32_t magic)
{
    return (magic == TK5_USERLOG_MAGIC) ? 1 : 0;
}

int tk5_userlog_hdr_valid(const tk5_userlog_hdr_t *hdr)
{
    if (hdr == NULL) {
        return 0;
    }
    return (hdr->magic == TK5_USERLOG_MAGIC &&
            hdr->count <= TK5_USERLOG_ROTATE_AT)
               ? 1
               : 0;
}
#endif /* TK5_HOST_TEST */

/* Stock fn_01e343ac: v - [g_ram_3cb0+264] + [g_ram_3cb0+260]. */
uint32_t tk5_userlog_flash_remap(uint32_t v, uint32_t slot260, uint32_t slot264)
{
    return (v - slot264) + slot260;
}

/* Stock fn_01e023ae: OR bit6 into a byte (device writes @0x1A1F88). */
uint8_t tk5_userlog_or_flag64(uint8_t v)
{
    return (uint8_t)(v | 64u);
}

/* Stock fn_01e34f22: null obj→1; lim==0→store; else if cursor>=lim→0. */
uint32_t tk5_userlog_buf_put(uint8_t **cursor_slot, uint32_t lim, uint8_t byte)
{
    uint8_t *cur;

    if (cursor_slot == NULL) {
        return 1u;
    }
    cur = *cursor_slot;
    if (lim != 0u) {
        if ((uint32_t)(uintptr_t)cur >= lim) {
            return 0u;
        }
    }
    *cur = byte;
    *cursor_slot = (uint8_t *)((uintptr_t)cur + 1u);
    return 1u;
}

#if !defined(TK5_HOST_TEST)
#include "tk5/ram_layout.h"
#include "ac632n/mmio.h"

uint32_t fn_01e343ac(uint32_t v)
{
    /* Stock: r1=g_ram_3cb0; r2=[r1+264]; r1=[r1+260]; return v-r2+r1. */
    const uint32_t slot264 =
        *(const volatile uint32_t *)(void *)(g_ram_3cb0 + 264);
    const uint32_t slot260 =
        *(const volatile uint32_t *)(void *)(g_ram_3cb0 + 260);

    return tk5_userlog_flash_remap(v, slot260, slot264);
}

void fn_01e023ae(void)
{
    /* Stock: r0=0x1A1F88; b[r0] |= 64; rts. */
    volatile uint8_t *p =
        (volatile uint8_t *)(uintptr_t)AC632N_MMIO_P11_SYS_1F88;
    *p = tk5_userlog_or_flag64(*p);
}
void fn_01e04c64(void) __attribute__((alias("fn_01e023ae")));

uint8_t fn_01e040ae(void)
{
    /* Stock: r0=g_ram_3cb0; r0=b[r0+144]; rts. */
    return *(const volatile uint8_t *)(void *)(g_ram_3cb0 + 144);
}

/* Printf core fn_01e35084 lives in src/sdk/device.c; forwards r2/r3 untouched. */
extern int fn_01e35084(char **p_dst, char *end, const char *fmt, void *ap);

int fn_01e352e4(char *dst, int remain, const char *fmt, void *ap)
{
    /* Stock: spill dst; end=dst+remain; call 35084(&local, end, fmt, ap). */
    char *local = dst;

    return fn_01e35084(&local, dst + remain, fmt, ap);
}

uint32_t fn_01e34f22(uint8_t **cursor_slot, uint32_t lim, uint32_t byte)
{
    return tk5_userlog_buf_put(cursor_slot, lim, (uint8_t)byte);
}
uint32_t tk5_userlog_buf_put_34f22(uint8_t **cursor_slot, uint32_t lim,
                                  uint32_t byte) __attribute__((alias("fn_01e34f22")));

/* Stock fn_01e34f40: printf-style pad + emit str via fn_01e34f22. */
uint32_t fn_01e34f40(uint8_t **cursor_slot, uint32_t lim, const char *str,
                     int32_t width, uint32_t flags)
{
    uint32_t written = 0u;
    uint32_t pad_byte = 32u;
    int32_t pad_rem;
    uint32_t slen = 0u;
    const uint8_t *p;
    uint32_t ch;

    if (width < 1) {
        pad_rem = 0;
    } else {
        p = (const uint8_t *)str;
        ch = *p++;
        if (ch != 0u) {
            while (p[slen] != 0u)
                slen++;
            slen++; /* include first byte already consumed */
        }
        pad_rem = (int32_t)slen < width ? width - (int32_t)slen : 0;
        pad_byte = 32u | (((flags << 3) & 16u));
        if ((flags & 1u) == 0u && pad_rem > 0) {
            while (pad_rem > 0) {
                if (fn_01e34f22(cursor_slot, lim, pad_byte) == 0u)
                    break;
                pad_rem--;
                written++;
            }
        }
    }

    p = (const uint8_t *)str;
    ch = *p++;
    while (ch != 0u) {
        if (fn_01e34f22(cursor_slot, lim, (uint32_t)(int32_t)(int8_t)ch) == 0u)
            break;
        written++;
        ch = *p++;
    }

    while (pad_rem > 0) {
        if (fn_01e34f22(cursor_slot, lim, pad_byte) == 0u)
            break;
        pad_rem--;
        written++;
    }
    return written;
}

/* Stock fn_01e34fd0: itoa/utoa into USERLOG buf via tip 34f22/34f40. */
uint32_t fn_01e34fd0(uint8_t **cursor_slot, uint32_t lim, uint32_t value,
                     uint32_t base, uint32_t signed_en, int32_t width,
                     uint32_t flags, int32_t alpha_off)
{
    char buf[12];
    char *p;
    uint32_t signed_mode;
    uint32_t need_minus;
    uint32_t u;
    uint32_t minus_written = 0u;
    uint32_t rem;
    uint32_t add;
    int32_t hex_bias;

    if (value == 0u) {
        buf[0] = '0';
        buf[1] = '\0';
        return fn_01e34f40(cursor_slot, lim, buf, width, flags);
    }

    buf[11] = '\0';
    p = &buf[11];
    signed_mode = ((signed_en != 0u) && (base == 10u)) ? 1u : 0u;
    need_minus = 0u;
    if (signed_mode != 0u && ((int32_t)value < 0)) {
        u = 0u - value;
        need_minus = 1u;
    } else {
        u = value;
    }

    hex_bias = alpha_off + 198;
    if (u != 0u) {
        for (;;) {
            uint32_t cur = u;

            rem = cur % base;
            add = (rem > 9u) ? (uint32_t)hex_bias : 0u;
            p--;
            *p = (char)(rem + add + 48u);
            u = cur / base;
            if (cur < base)
                break;
        }
    }

    if (need_minus != 0u) {
        if (width != 0 && (flags & 2u) != 0u) {
            minus_written =
                (fn_01e34f22(cursor_slot, lim, 45u) != 0u) ? 1u : 0u;
            width -= (int32_t)minus_written;
        } else {
            p--;
            *p = '-';
        }
    }

    return fn_01e34f40(cursor_slot, lim, p, width, flags) + minus_written;
}
#endif /* !TK5_HOST_TEST */

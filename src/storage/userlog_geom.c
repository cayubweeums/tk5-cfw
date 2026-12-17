/* USERLOG ring-buffer geometry — stock fn_01e041a0 / fn_01e0a3a6 parity.
 *
 * 64B fixed records (seek = index << 6), rotation at count >= 0x80 down to
 * 0x40 (retaining newest 64 records), max payload 0x3F (63B + NUL), header
 * magic 0x12345678 (valid count 0..0x80 inclusive; >= 129 triggers recovery).
 */
#include "tk5/storage.h"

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

/* Stock fn_01e343ac: v - [g_ram_3cb0+264] + [g_ram_3cb0+260]. */
uint32_t tk5_userlog_flash_remap(uint32_t v, uint32_t slot260, uint32_t slot264)
{
    return (v - slot264) + slot260;
}

#if !defined(TK5_HOST_TEST)
#include "tk5/ram_layout.h"

uint32_t fn_01e343ac(uint32_t v)
{
    /* Stock: r1=g_ram_3cb0; r2=[r1+264]; r1=[r1+260]; return v-r2+r1. */
    const uint32_t slot264 =
        *(const volatile uint32_t *)(void *)(g_ram_3cb0 + 264);
    const uint32_t slot260 =
        *(const volatile uint32_t *)(void *)(g_ram_3cb0 + 260);

    return tk5_userlog_flash_remap(v, slot260, slot264);
}
#endif /* !TK5_HOST_TEST */

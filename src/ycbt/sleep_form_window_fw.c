/* NON_MATCHING — readable C draft of FUN_01e03d44 (unix → calendar window unpack).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e03d44.s
 * (kind=asm, INCLUDE_ASM, stock_size=272). Do NOT flip units.json. tk5_-prefixed.
 *
 * ABI (.lst + wave85-force): r0=out, r1=unix_ts.
 * Out layout (8B): u16 year; u8 mon; u8 day; u8 hour; u8 min; u8 sec; u8 wday.
 * Used by form writers as "window read" for start/end VAs.
 */
#include <stdint.h>

extern uint32_t tk5_month_days(uint32_t leap, uint32_t mon_idx); /* FUN_01e03c38 */

typedef struct {
    uint16_t year;
    uint8_t  mon;
    uint8_t  day;
    uint8_t  hour;
    uint8_t  min;
    uint8_t  sec;
    uint8_t  wday;
} tk5_cal_window_t;

uint32_t tk5_form_window_unpack(tk5_cal_window_t *out, uint32_t ts)
{
    uint32_t days = ts / 86400u;
    uint32_t rem  = ts % 86400u;
    uint16_t year = 2000;
    uint32_t leap;
    uint8_t  mon = 13;
    uint32_t mdays;
    uint16_t y_adj;
    uint8_t  mon_adj;
    int      wday;

    for (;;) {
        uint32_t y = year;
        uint32_t diy = ((y % 400u) == 0u || ((y % 100u) != 0u && (y & 3u) == 0u))
                       ? 366u : 365u;
        if ((days & 0xffffu) < diy)
            break;
        days = (days & 0xffffu) - diy;
        year++;
    }

    leap = ((year % 400u) == 0u || ((year % 100u) != 0u && (year & 3u) == 0u)) ? 1u : 0u;
    for (;;) {
        mdays = tk5_month_days(leap, (uint32_t)(mon - 13u));
        if ((days & 0xffffu) < mdays)
            break;
        days = (days & 0xffffu) - mdays;
        mon++;
    }

    /* .lst 0xb4: if (mdays_hi > 1) keep year; else year-1 and mon=bVar8 (wave85). */
    mon_adj = (uint8_t)(mon - 12u);
    y_adj = year;
    if (mdays <= 1u) {
        mon_adj = mon;
        y_adj = (uint16_t)(year - 1u);
    }

    out->year = year;                         /* .lst 0xbe: h[out+0]=year */
    out->mon  = (uint8_t)(mon - 12u);         /* .lst 0xc2 */
    out->day  = (uint8_t)((days & 0xffffu) + 1u);
    out->hour = (uint8_t)(rem / 3600u);
    out->min  = (uint8_t)((rem % 3600u) / 60u);
    out->sec  = (uint8_t)(rem % 60u);

    wday = (int)((((days + 1u) & 0xffu) + (uint32_t)mon_adj * 2u + y_adj
                  + (y_adj >> 2) - (y_adj / 100u) + (y_adj / 400u)
                  + ((uint32_t)mon_adj * 3u + 3u) / 5u) % 7u);
    out->wday = (uint8_t)wday;
    return (uint32_t)wday;
}

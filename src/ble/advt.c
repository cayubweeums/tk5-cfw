/* Host-safe ADV restart policy (Slice 3.6).
 *
 * Soft: src/ycbt/advt_fw.h — CUS_ADVT/ADVT 60s soft-timers. No tip REPLACE.
 */
#include "tk5/ycbt.h"

uint32_t tk5_advt_period_ms(void)
{
    return TK5_ADVT_PERIOD_MS;
}

uint32_t tk5_adv_interval_raw(void)
{
    return TK5_ADV_INTERVAL_RAW;
}

int tk5_adv_rescan_wait_ok(uint32_t seconds)
{
    return (seconds >= TK5_ADV_RESCAN_FLOOR_S) &&
           (seconds <= TK5_ADV_RESCAN_CEIL_S);
}

int tk5_adv_case_prompt(uint32_t consecutive_misses)
{
    return consecutive_misses >= TK5_ADV_CASE_PROMPT_MISS;
}

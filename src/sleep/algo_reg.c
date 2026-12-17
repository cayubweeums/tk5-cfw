/* Host-safe algo registry bit helpers (Slice 3.5).
 *
 * Soft: src/ycbt/algo_fw.c. Pure masks/slots/evt ids — no tip REPLACE.
 */
#include "tk5/sleep.h"

uint32_t tk5_algo_tick_cache(uint32_t cached, uint32_t sample)
{
    return sample ? sample : cached;
}

int tk5_algo_evt_known(uint32_t cls)
{
    return cls == TK5_ALGO_EVT_STEPS || cls == TK5_ALGO_EVT_SLEEP ||
           cls == TK5_ALGO_EVT_BLE_FRAME || cls == TK5_ALGO_EVT_ACT_STATE ||
           cls == TK5_ALGO_EVT_IMU_ID;
}

uint32_t tk5_algo_enable_bits(uint32_t current, uint32_t mask)
{
    return current | mask;
}

uint32_t tk5_algo_disable_bits(uint32_t current, uint32_t mask)
{
    return current ^ (current & mask); /* XOR-clear, same as stock */
}

int tk5_algo_slot_valid(uint32_t slot)
{
    return slot < TK5_ALGO_SLOT_MAX;
}

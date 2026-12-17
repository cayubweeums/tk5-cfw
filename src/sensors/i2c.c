/* Host-safe I2C addr packing (Slice 3.2).
 *
 * Soft drafts in src/ycbt/i2c_fw.c; inline uint8_t helpers already live in
 * sensors.h. This TU owns the uint32_t stock-shaped packers used by device
 * drafts — host-testable, no MMIO, no tip REPLACE.
 */
#include "tk5/sensors.h"

uint32_t tk5_i2c_write_addr(uint8_t addr7)
{
    return (uint32_t)(addr7 & 0x7fu) << 1;
}

uint32_t tk5_i2c_read_addr(uint8_t addr7)
{
    return ((uint32_t)(addr7 & 0x7fu) << 1) | 1u;
}

uint32_t tk5_algo_probe_class(int xfer_ok)
{
    return xfer_ok ? TK5_ALGO_PROBE_CLASS_ID : 0u;
}

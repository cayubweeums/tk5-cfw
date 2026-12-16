/* NON_MATCHING — BODY 0x0533 companion to history_fw.
 * Live proof: q32s-out/gate-c-suite-a-20261214/history-quick.jsonl (BODY OK 1904).
 *
 * Cite-only deepening (2026-12-14):
 * - Orbit 28B / 0x051A EMPTY|FC (body_history_fw.h); Suite A 1904 B.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "body_history_fw.h"

int tk5_body_record_count(unsigned bytes)
{
    if (bytes % TK5_BODY_RECORD_BYTES)
        return -1;
    return (int)(bytes / TK5_BODY_RECORD_BYTES);
}

/* RCSP mutual authentication (AE00 auth plane) and OTA domain types.
 *
 * Verified against stock 1.20 disassembly fn_01e01606:
 *   - Type 0: 16B random challenge  (wire: 00 || chal[16], 17B)
 *   - Type 1: 16B E1 response       (wire: 01 || resp[16], 17B)
 *   - Type 2: AUTH_OK "pass"        (wire: 02 || "pass",    5B; 0x73736170 LE)
 */
#ifndef TK5_OTA_H
#define TK5_OTA_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_RCSP_AUTH_CHALLENGE_LEN  16u
#define TK5_RCSP_AUTH_RESPONSE_LEN   16u
#define TK5_RCSP_AUTH_CHAL_PKT_LEN   17u /* 1B type + 16B challenge */
#define TK5_RCSP_AUTH_RESP_PKT_LEN   17u /* 1B type + 16B response */
#define TK5_RCSP_AUTH_PASS_PKT_LEN   5u  /* 1B type + 4B "pass" */
#define TK5_RCSP_AUTH_PASS_U32_LE    0x73736170u /* "pass" little-endian */

#define TK5_RCSP_AUTH_FLAG_PEER_PASS  0x01u /* b[0x38B0+36] bit 0 */
#define TK5_RCSP_AUTH_FLAG_LOCAL_PASS 0x02u /* b[0x38B0+36] bit 1 */

typedef enum {
    TK5_RCSP_AUTH_PKT_UNKNOWN   = -1,
    TK5_RCSP_AUTH_PKT_CHALLENGE =  0,
    TK5_RCSP_AUTH_PKT_RESPONSE  =  1,
    TK5_RCSP_AUTH_PKT_PASS      =  2
} tk5_rcsp_auth_pkt_type_t;

typedef struct {
    tk5_rcsp_auth_pkt_type_t type;
    const uint8_t           *payload;
    size_t                   payload_len;
} tk5_rcsp_auth_pkt_t;

typedef struct {
    uint8_t  auth_flags;
    uint8_t  auth_ok;
    uint32_t tx_ready;
    uint8_t  expected_resp[TK5_RCSP_AUTH_RESPONSE_LEN];
} tk5_ota_ctx_t;

/* Write 5-byte AUTH_OK reply (02 || "pass") into out; returns 5 or -1. */
int tk5_rcsp_auth_build_pass_reply(uint8_t *out, size_t out_cap);

/* Build 17-byte type-0 challenge or type-1 response packets; returns 17 or -1. */
int tk5_rcsp_auth_build_challenge_pkt(uint8_t *out, size_t out_cap,
                                      const uint8_t chal[TK5_RCSP_AUTH_CHALLENGE_LEN]);
int tk5_rcsp_auth_build_response_pkt(uint8_t *out, size_t out_cap,
                                     const uint8_t resp[TK5_RCSP_AUTH_RESPONSE_LEN]);

/* Parse auth packet type byte: returns 0, 1, or 2; -1 on NULL/empty/unknown. */
int tk5_rcsp_auth_parse_type(const uint8_t *pkt, size_t len);

/* Returns 1 iff payload has >= 4 bytes starting with LE "pass" (0x73736170). */
int tk5_rcsp_auth_is_pass_payload(const uint8_t *payload, size_t len);

/* Parse and validate wire length & "pass" payload for a full auth packet.
 * Returns 0 on success or negative error code. */
int tk5_rcsp_auth_parse_pkt(const uint8_t *pkt, size_t len,
                            tk5_rcsp_auth_pkt_t *out);

#ifdef __cplusplus
}
#endif

#endif /* TK5_OTA_H */

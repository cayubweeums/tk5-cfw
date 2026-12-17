/* RCSP mutual-auth pure wire helpers — stock fn_01e01606 parity.
 *
 * Freestanding C11 (zero libc dependencies). Auth plane only (00/01/02 packets).
 */
#include "tk5/ota.h"

static int build_pkt17(uint8_t *out, size_t out_cap, uint8_t ptype,
                       const uint8_t data[16])
{
    size_t i;

    if (out == NULL || data == NULL || out_cap < TK5_RCSP_AUTH_CHAL_PKT_LEN) {
        return -1;
    }
    out[0] = ptype;
    for (i = 0u; i < 16u; ++i) {
        out[1u + i] = data[i];
    }
    return (int)TK5_RCSP_AUTH_CHAL_PKT_LEN;
}

int tk5_rcsp_auth_build_pass_reply(uint8_t *out, size_t out_cap)
{
    if (out == NULL || out_cap < TK5_RCSP_AUTH_PASS_PKT_LEN) {
        return -1;
    }
    out[0] = (uint8_t)TK5_RCSP_AUTH_PKT_PASS;
    out[1] = (uint8_t)'p';
    out[2] = (uint8_t)'a';
    out[3] = (uint8_t)'s';
    out[4] = (uint8_t)'s';
    return (int)TK5_RCSP_AUTH_PASS_PKT_LEN;
}

int tk5_rcsp_auth_build_challenge_pkt(uint8_t *out, size_t out_cap,
                                      const uint8_t chal[TK5_RCSP_AUTH_CHALLENGE_LEN])
{
    return build_pkt17(out, out_cap, (uint8_t)TK5_RCSP_AUTH_PKT_CHALLENGE, chal);
}

int tk5_rcsp_auth_build_response_pkt(uint8_t *out, size_t out_cap,
                                     const uint8_t resp[TK5_RCSP_AUTH_RESPONSE_LEN])
{
    return build_pkt17(out, out_cap, (uint8_t)TK5_RCSP_AUTH_PKT_RESPONSE, resp);
}

int tk5_rcsp_auth_parse_type(const uint8_t *pkt, size_t len)
{
    if (pkt == NULL || len == 0u || pkt[0] > 2u) {
        return (int)TK5_RCSP_AUTH_PKT_UNKNOWN;
    }
    return (int)pkt[0];
}

int tk5_rcsp_auth_is_pass_payload(const uint8_t *payload, size_t len)
{
    uint32_t v;

    if (payload == NULL || len < 4u) {
        return 0;
    }
    v = (uint32_t)payload[0]
      | ((uint32_t)payload[1] << 8)
      | ((uint32_t)payload[2] << 16)
      | ((uint32_t)payload[3] << 24);
    return (v == TK5_RCSP_AUTH_PASS_U32_LE) ? 1 : 0;
}

int tk5_rcsp_auth_parse_pkt(const uint8_t *pkt, size_t len,
                            tk5_rcsp_auth_pkt_t *out)
{
    int ptype;
    size_t need;

    if (pkt == NULL || out == NULL) {
        return -1;
    }
    ptype = tk5_rcsp_auth_parse_type(pkt, len);
    if (ptype < 0) {
        return -2;
    }

    need = (ptype == (int)TK5_RCSP_AUTH_PKT_PASS)
               ? TK5_RCSP_AUTH_PASS_PKT_LEN
               : TK5_RCSP_AUTH_CHAL_PKT_LEN;
    if (len < need) {
        return -3;
    }
    if (ptype == (int)TK5_RCSP_AUTH_PKT_PASS &&
        !tk5_rcsp_auth_is_pass_payload(pkt + 1u, len - 1u)) {
        return -4;
    }

    out->type        = (tk5_rcsp_auth_pkt_type_t)ptype;
    out->payload     = pkt + 1u;
    out->payload_len = need - 1u;
    return 0;
}

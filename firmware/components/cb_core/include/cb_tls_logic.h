// cb_tls_logic.h - HTTPS on the unit (R29, security catalogue VK-15): the hardware-free rules. PC-tested in
// test/host/test_tls.cpp; the device side (key, certificate, two servers) is main/cb_tls.cpp and main/cb_status.cpp.
//
// Two servers run side by side:
//   port 443 (HTTPS) - status page, maintenance, setup from the home network: everything.
//   port 80  (HTTP)  - only what must stay plain:
//     * every request from the setup access point (the device code is the WiFi password there, and phones detect a
//       captive portal only over HTTP),
//     * POST /pair - the pairing offer of the outdoor unit; it is sealed with a key from the indoor unit's device
//       code (cb_pairing_logic.h), so it needs no transport protection, and the outdoor unit does not know the
//       indoor unit's certificate,
//     * reading requests from the home network get a redirect to the same address over HTTPS,
//     * everything else (writing requests from the home network) is refused with a hint - an old bookmark or PC
//       tool must not keep working unprotected.
#pragma once

#include <cstddef>
#include <cstdint>

namespace cb {

enum class PlainHttp : uint8_t { Serve, Redirect, Refuse };

// method "GET"/"HEAD"/"POST"/"PUT"...; path without query ("/pair"); from_ap: the request came in over the setup
// access point (cb_setup_from_ap).
PlainHttp plain_http_route(bool from_ap, const char *method, const char *path);

// The redirect target "https://<host><uri>". host: the Host header (nullptr = missing); a port is dropped, anything
// that is not a plain host name or IPv4 address (letters, digits, '.', '-') falls back to fallback_host. uri: the
// request URI incl. query; anything but printable ASCII without spaces becomes "/". False only if out is too small.
bool https_location(const char *host, const char *uri, const char *fallback_host, char *out, size_t cap);

// Fingerprint of the certificate (SHA-256 of its DER form), as the browsers show it:
//   short: the first 8 bytes "A1 B2 C3 D4 E5 F6 07 18" (label and status page, 23 characters + NUL),
//   full:  all 32 bytes "A1:B2:...:EF" (95 characters + NUL, console and PC tools).
constexpr size_t kFingerprintShortLen = 24;
constexpr size_t kFingerprintFullLen = 96;
void fingerprint_short(const uint8_t sha256[32], char out[kFingerprintShortLen]);
void fingerprint_full(const uint8_t sha256[32], char out[kFingerprintFullLen]);

}  // namespace cb

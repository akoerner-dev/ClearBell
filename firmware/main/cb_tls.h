// cb_tls.h - the unit's own key and certificate for HTTPS (R29, VK-15).
//
// The key pair (ECDSA P-256) is made ON the chip the first time this firmware starts and never leaves it: it lives
// in the nvs partition, namespace "cb_tls", which hardening stage B encrypts and the factory reset keeps (the label
// with the fingerprint stays valid). The certificate is self-signed for clearbell-<serial>.local with fixed dates
// (2026-01-01 .. 2099-12-31), so it does not depend on the clock. The fingerprint (SHA-256 of the certificate) goes
// on the label (cb.py werk reads it with the console command "cert") and on the status page.
#pragma once

#include <cstddef>
#include <cstdint>

#include "cb_tls_logic.h"

// Loads the key and certificate or makes new ones. Call after cb_nvs_secure_begin() and cb_provisioning_begin().
// False: no usable certificate (the web server then runs over HTTP only and says so in the log).
bool cb_tls_begin();
bool cb_tls_ready();
// DER forms for esp_https_server (valid while the unit runs).
const uint8_t *cb_tls_cert_der(size_t *len);
const uint8_t *cb_tls_key_der(size_t *len);
// "A1 B2 C3 D4 E5 F6 07 18" / "A1:B2:...", "" if not ready.
const char *cb_tls_fingerprint_short();
const char *cb_tls_fingerprint_full();

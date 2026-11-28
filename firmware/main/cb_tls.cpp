// cb_tls.cpp - see cb_tls.h.
#include "cb_tls.h"

#include <Arduino.h>
#include <esp_random.h>
#include <mbedtls/ecp.h>
#include <mbedtls/oid.h>
#include <mbedtls/pk.h>
#include <mbedtls/sha256.h>
#include <mbedtls/x509_crt.h>
#include <nvs.h>

#include <cstdio>
#include <cstring>

#include "cb_bytes.h"
#include "cb_console.h"
#include "cb_crypto.h"
#include "cb_log.h"
#include "cb_nvs_secure.h"
#include "cb_provisioning.h"

namespace {

constexpr const char *kNs = "cb_tls";  // in "nvs": encrypted by stage B, kept by the factory reset
constexpr const char *kNotBefore = "20260101000000";
constexpr const char *kNotAfter = "20991231235959";

uint8_t cert_buf[800];
size_t cert_len = 0;
uint8_t key_buf[160];
size_t key_len = 0;
char fp_short[cb::kFingerprintShortLen] = "";
char fp_full[cb::kFingerprintFullLen] = "";
bool ready = false;
bool made_now = false;

int rng(void *, unsigned char *out, size_t len) {
  esp_fill_random(out, len);  // hardware RNG; true random while the radio runs, which it does here
  return 0;
}

// The key belongs to the certificate and the certificate names this unit.
bool usable(const uint8_t *crt, size_t crt_len, const uint8_t *key, size_t klen) {
  mbedtls_x509_crt c;
  mbedtls_pk_context k;
  mbedtls_x509_crt_init(&c);
  mbedtls_pk_init(&k);
  bool ok = mbedtls_x509_crt_parse_der(&c, crt, crt_len) == 0 &&
            mbedtls_pk_parse_key(&k, key, klen, nullptr, 0, rng, nullptr) == 0 &&
            mbedtls_pk_check_pair(&c.pk, &k, rng, nullptr) == 0;
  if (ok) {
    char want[48], subject[128];
    snprintf(want, sizeof want, "CN=clearbell-%s.local", cb_prov().serial);
    ok = mbedtls_x509_dn_gets(subject, sizeof subject, &c.subject) > 0 && strstr(subject, want) != nullptr;
  }
  mbedtls_pk_free(&k);
  mbedtls_x509_crt_free(&c);
  return ok;
}

bool load() {
  nvs_handle_t h;
  if (nvs_open(kNs, NVS_READONLY, &h) != ESP_OK) return false;
  size_t cl = sizeof cert_buf, kl = sizeof key_buf;
  bool ok = nvs_get_blob(h, "crt", cert_buf, &cl) == ESP_OK && nvs_get_blob(h, "key", key_buf, &kl) == ESP_OK;
  nvs_close(h);
  if (!ok) return false;
  cert_len = cl;
  key_len = kl;
  return true;
}

bool save() {
  nvs_handle_t h;
  if (nvs_open(kNs, NVS_READWRITE, &h) != ESP_OK) return false;
  bool ok = nvs_set_blob(h, "crt", cert_buf, cert_len) == ESP_OK && nvs_set_blob(h, "key", key_buf, key_len) == ESP_OK &&
            nvs_commit(h) == ESP_OK;
  nvs_close(h);
  return ok;
}

bool make() {
  char host[40], subject[80];
  snprintf(host, sizeof host, "clearbell-%s.local", cb_prov().serial);
  snprintf(subject, sizeof subject, "CN=%s,O=ClearBell", host);
  mbedtls_pk_context key;
  mbedtls_x509write_cert crt;
  mbedtls_pk_init(&key);
  mbedtls_x509write_crt_init(&crt);
  uint8_t sn[16];
  cb::random_bytes(sn, sizeof sn);
  sn[0] = (uint8_t)((sn[0] & 0x7f) | 0x40);  // positive, no leading zero byte (RFC 5280 4.1.2.2)
  mbedtls_x509_san_list san = {};
  san.node.type = MBEDTLS_X509_SAN_DNS_NAME;
  san.node.san.unstructured_name.p = (unsigned char *)host;
  san.node.san.unstructured_name.len = strlen(host);
  mbedtls_asn1_sequence eku = {};
  eku.buf.tag = MBEDTLS_ASN1_OID;
  eku.buf.p = (unsigned char *)MBEDTLS_OID_SERVER_AUTH;
  eku.buf.len = MBEDTLS_OID_SIZE(MBEDTLS_OID_SERVER_AUTH);
  static uint8_t der[sizeof cert_buf];
  static uint8_t kder[sizeof key_buf];
  int n = -1, kn = -1;
  bool ok = mbedtls_pk_setup(&key, mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY)) == 0 &&
            mbedtls_ecp_gen_key(MBEDTLS_ECP_DP_SECP256R1, mbedtls_pk_ec(key), rng, nullptr) == 0;
  if (ok) {
    mbedtls_x509write_crt_set_version(&crt, MBEDTLS_X509_CRT_VERSION_3);
    mbedtls_x509write_crt_set_md_alg(&crt, MBEDTLS_MD_SHA256);
    mbedtls_x509write_crt_set_subject_key(&crt, &key);
    mbedtls_x509write_crt_set_issuer_key(&crt, &key);
    ok = mbedtls_x509write_crt_set_subject_name(&crt, subject) == 0 &&
         mbedtls_x509write_crt_set_issuer_name(&crt, subject) == 0 &&
         mbedtls_x509write_crt_set_serial_raw(&crt, sn, sizeof sn) == 0 &&
         mbedtls_x509write_crt_set_validity(&crt, kNotBefore, kNotAfter) == 0 &&
         mbedtls_x509write_crt_set_basic_constraints(&crt, 0, -1) == 0 &&
         mbedtls_x509write_crt_set_key_usage(&crt, MBEDTLS_X509_KU_DIGITAL_SIGNATURE) == 0 &&
         mbedtls_x509write_crt_set_ext_key_usage(&crt, &eku) == 0 &&
         mbedtls_x509write_crt_set_subject_alternative_name(&crt, &san) == 0;
  }
  if (ok) {
    n = mbedtls_x509write_crt_der(&crt, der, sizeof der, rng, nullptr);  // written at the END of the buffer
    kn = mbedtls_pk_write_key_der(&key, kder, sizeof kder);
    ok = n > 0 && kn > 0;
  }
  if (ok) {
    memcpy(cert_buf, der + sizeof der - n, n);
    cert_len = (size_t)n;
    memcpy(key_buf, kder + sizeof kder - kn, kn);
    key_len = (size_t)kn;
  }
  cb::secure_zero(kder, sizeof kder);
  mbedtls_x509write_crt_free(&crt);
  mbedtls_pk_free(&key);
  return ok;
}

void fingerprint() {
  uint8_t sha[32];
  mbedtls_sha256(cert_buf, cert_len, sha, 0);
  cb::fingerprint_short(sha, fp_short);
  cb::fingerprint_full(sha, fp_full);
}

// Console: the fingerprint for the label (cb.py werk) and for checking a browser. Never the key.
void cmd_cert(const char *) {
  if (!ready) {
    cb_log("cert: NONE - web page over HTTP only");
    return;
  }
  cb_log("cert: clearbell-%s.local, valid %.8s..%.8s, %u B, made %s", cb_prov().serial, kNotBefore, kNotAfter,
         (unsigned)cert_len, made_now ? "at this start" : "earlier");
  cb_log("cert: fingerprint %s", fp_short);
  cb_log("cert: sha256 %s", fp_full);
}

}  // namespace

bool cb_tls_begin() {
  cb_console_add("cert", "HTTPS certificate of this unit: fingerprint (label) and SHA-256", cmd_cert);
  if (load() && usable(cert_buf, cert_len, key_buf, key_len)) {
    ready = true;
  } else {
    bool had = cert_len > 0;
    uint32_t t0 = millis();
    ready = make() && usable(cert_buf, cert_len, key_buf, key_len) && save();
    made_now = ready;
    if (had) cb_log("tls: stored certificate unusable - made a NEW one (the fingerprint on the label no longer fits)");
    cb_log("tls: key and certificate %s on the chip (%lu ms)", ready ? "made" : "NOT made", (unsigned long)(millis() - t0));
  }
  if (!ready) {
    cert_len = key_len = 0;
    return false;
  }
  fingerprint();
  cb_log("tls: certificate clearbell-%s.local, fingerprint %s, storage %s", cb_prov().serial, fp_short,
         cb_nvs_secure_state());
  return true;
}

bool cb_tls_ready() { return ready; }

const uint8_t *cb_tls_cert_der(size_t *len) {
  *len = cert_len;
  return cert_buf;
}

const uint8_t *cb_tls_key_der(size_t *len) {
  *len = key_len;
  return key_buf;
}

const char *cb_tls_fingerprint_short() { return fp_short; }
const char *cb_tls_fingerprint_full() { return fp_full; }

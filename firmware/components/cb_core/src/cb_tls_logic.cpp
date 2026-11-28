// cb_tls_logic.cpp - see cb_tls_logic.h.
#include "cb_tls_logic.h"

#include <cstdio>
#include <cstring>

namespace cb {

namespace {
bool is(const char *a, const char *b) { return a && !strcmp(a, b); }

// Length of the host part (before ':'), 0 if it is not a plain host name / IPv4 address.
size_t host_len(const char *host) {
  if (!host) return 0;
  size_t n = strcspn(host, ":");
  if (n == 0 || n > 63) return 0;
  for (size_t i = 0; i < n; i++) {
    char c = host[i];
    bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '-';
    if (!ok) return 0;
  }
  if (host[n] == ':') {  // only a numeric port may follow
    const char *p = host + n + 1;
    if (!*p) return 0;
    for (; *p; p++)
      if (*p < '0' || *p > '9') return 0;
  }
  return n;
}

bool uri_ok(const char *uri) {
  if (!uri || uri[0] != '/' || strlen(uri) > 200) return false;
  for (const char *p = uri; *p; p++)
    if ((unsigned char)*p <= 0x20 || (unsigned char)*p >= 0x7f) return false;
  return true;
}

const char kHex[] = "0123456789ABCDEF";
}  // namespace

PlainHttp plain_http_route(bool from_ap, const char *method, const char *path) {
  if (from_ap) return PlainHttp::Serve;
  if (is(method, "POST") && is(path, "/pair")) return PlainHttp::Serve;
  if (is(method, "GET") || is(method, "HEAD")) return PlainHttp::Redirect;
  return PlainHttp::Refuse;
}

bool https_location(const char *host, const char *uri, const char *fallback_host, char *out, size_t cap) {
  size_t n = host_len(host);
  const char *h = host;
  if (!n) {
    h = fallback_host ? fallback_host : "";
    n = strlen(h);
  }
  const char *u = uri_ok(uri) ? uri : "/";
  int w = snprintf(out, cap, "https://%.*s%s", (int)n, h, u);
  return w > 0 && (size_t)w < cap;
}

void fingerprint_short(const uint8_t sha256[32], char out[kFingerprintShortLen]) {
  char *o = out;
  for (int i = 0; i < 8; i++) {
    if (i) *o++ = ' ';
    *o++ = kHex[sha256[i] >> 4];
    *o++ = kHex[sha256[i] & 15];
  }
  *o = 0;
}

void fingerprint_full(const uint8_t sha256[32], char out[kFingerprintFullLen]) {
  char *o = out;
  for (int i = 0; i < 32; i++) {
    if (i) *o++ = ':';
    *o++ = kHex[sha256[i] >> 4];
    *o++ = kHex[sha256[i] & 15];
  }
  *o = 0;
}

}  // namespace cb

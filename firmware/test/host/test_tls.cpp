// test_tls.cpp - HTTPS on the unit (R29): which plain-HTTP requests are served, redirected or refused, the redirect
// target, and the fingerprint format. cb_tls_logic.h; the Origin part of R29 is in test_http_guard.cpp.
#include <cstring>

#include "cb_tls_logic.h"
#include "mini_test.h"

using namespace cb;

TEST(tls_plain_http_serves_the_setup_access_point) {
  CHECK(plain_http_route(true, "GET", "/") == PlainHttp::Serve);
  CHECK(plain_http_route(true, "POST", "/setup/save") == PlainHttp::Serve);
  CHECK(plain_http_route(true, "GET", "/generate_204") == PlainHttp::Serve);  // captive portal probe
}

TEST(tls_plain_http_keeps_the_sealed_pairing_offer) {
  CHECK(plain_http_route(false, "POST", "/pair") == PlainHttp::Serve);
  // only exactly that: the page's own pairing requests go over HTTPS
  CHECK(plain_http_route(false, "POST", "/pair/start") == PlainHttp::Refuse);
  CHECK(plain_http_route(false, "POST", "/pair/remove") == PlainHttp::Refuse);
  CHECK(plain_http_route(false, "GET", "/pair/list") == PlainHttp::Redirect);
}

TEST(tls_plain_http_redirects_reading_and_refuses_writing_from_home) {
  CHECK(plain_http_route(false, "GET", "/") == PlainHttp::Redirect);
  CHECK(plain_http_route(false, "HEAD", "/status.json") == PlainHttp::Redirect);
  CHECK(plain_http_route(false, "POST", "/settings") == PlainHttp::Refuse);
  CHECK(plain_http_route(false, "PUT", "/update") == PlainHttp::Refuse);
  CHECK(plain_http_route(false, "POST", "/phone/add") == PlainHttp::Refuse);
  CHECK(plain_http_route(false, nullptr, "/") == PlainHttp::Refuse);
}

TEST(tls_redirect_keeps_host_and_path) {
  char o[96];
  CHECK(https_location("clearbell-a1b2c3.local", "/", "192.168.1.5", o, sizeof o));
  CHECK(!strcmp(o, "https://clearbell-a1b2c3.local/"));
  CHECK(https_location("192.168.1.5:80", "/status.json?x=1", "192.168.1.5", o, sizeof o));
  CHECK(!strcmp(o, "https://192.168.1.5/status.json?x=1"));  // port 80 dropped
  CHECK(https_location("CLEARBELL-A1B2C3.fritz.box", "/", "x", o, sizeof o));
  CHECK(!strcmp(o, "https://CLEARBELL-A1B2C3.fritz.box/"));
}

TEST(tls_redirect_never_reflects_strange_input) {
  char o[96];
  CHECK(https_location(nullptr, "/", "192.168.1.5", o, sizeof o));
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("evil.example/x", "/", "192.168.1.5", o, sizeof o));  // slash in the host
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("a@b", "/", "192.168.1.5", o, sizeof o));
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("host:80x", "/", "192.168.1.5", o, sizeof o));  // non-numeric port
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("[::1]", "/", "192.168.1.5", o, sizeof o));  // IPv6 literal: not offered
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("", "/", "192.168.1.5", o, sizeof o));
  CHECK(!strcmp(o, "https://192.168.1.5/"));
  CHECK(https_location("h", "/a\r\nSet-Cookie: x", "f", o, sizeof o));  // header injection
  CHECK(!strcmp(o, "https://h/"));
  CHECK(https_location("h", "//evil.example/", "f", o, sizeof o));  // stays on host h (path "//evil...")
  CHECK(!strncmp(o, "https://h//", 11));
  CHECK(https_location("h", "relative", "f", o, sizeof o));
  CHECK(!strcmp(o, "https://h/"));
  char longhost[80];
  memset(longhost, 'a', sizeof longhost - 1);
  longhost[sizeof longhost - 1] = 0;
  CHECK(https_location(longhost, "/", "f", o, sizeof o));  // 79 characters: too long for a name
  CHECK(!strcmp(o, "https://f/"));
}

TEST(tls_redirect_reports_a_small_buffer) {
  char o[12];
  CHECK(!https_location("clearbell-a1b2c3.local", "/", "x", o, sizeof o));
}

TEST(tls_fingerprint_formats) {
  uint8_t sha[32];
  for (int i = 0; i < 32; i++) sha[i] = (uint8_t)(i * 17 + 0xA1);
  char s[kFingerprintShortLen], f[kFingerprintFullLen];
  fingerprint_short(sha, s);
  CHECK(!strcmp(s, "A1 B2 C3 D4 E5 F6 07 18"));
  CHECK_EQ(strlen(s), kFingerprintShortLen - 1);
  fingerprint_full(sha, f);
  CHECK_EQ(strlen(f), kFingerprintFullLen - 1);
  CHECK(!strncmp(f, "A1:B2:C3:D4:E5:F6:07:18:", 24));
  CHECK(f[94] != ':' && f[2] == ':');
}

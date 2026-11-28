// cb_http_util.cpp - see cb_http_util.h.
#include "cb_http_util.h"

#include <Arduino.h>
#include <WiFi.h>
#include <lwip/sockets.h>

#include "cb_modes.h"
#include "cb_provisioning.h"
#include "cb_setup.h"
#include "cb_tls_logic.h"

namespace {
int recv_fn(void *ctx, char *buf, size_t len) { return httpd_req_recv(static_cast<httpd_req_t *>(ctx), buf, len); }
uint32_t now_fn() { return millis(); }

// Header into buf ("" if missing or too long); returns buf or nullptr when missing.
const char *header(httpd_req_t *req, const char *name, char *buf, size_t cap) {
  size_t l = httpd_req_get_hdr_value_len(req, name);
  if (!l || l >= cap || httpd_req_get_hdr_value_str(req, name, buf, cap) != ESP_OK) return nullptr;
  return buf;
}
}  // namespace

cb::BodyReader cb_http_reader(httpd_req_t *req, uint32_t total_ms) {
  return cb::BodyReader(recv_fn, req, now_fn, total_ms);
}

bool cb_http_read_body(httpd_req_t *req, char *buf, size_t cap, uint32_t total_ms) {
  size_t len = req->content_len;
  if (len == 0 || len >= cap) return false;
  cb::BodyReader r = cb_http_reader(req, total_ms);
  if (!cb::read_full(r, buf, len)) return false;
  buf[len] = 0;
  return true;
}

uint32_t cb_http_peer_ipv4(httpd_req_t *req) {
  struct sockaddr_in6 a = {};
  socklen_t len = sizeof a;
  if (getpeername(httpd_req_to_sockfd(req), (struct sockaddr *)&a, &len) != 0) return 0;
  if (a.sin6_family == AF_INET6) return a.sin6_addr.un.u32_addr[3];  // v4-mapped
  return ((struct sockaddr_in *)&a)->sin_addr.s_addr;
}

cb::AccessInput cb_access_input(httpd_req_t *req) {
  const CbProvisioning &p = cb_prov();
  cb::AccessInput in;
  in.mode = cb_mode();
  in.from_ap = cb_setup_from_ap(req);
  in.provisioned = p.valid;
  in.flat_set = p.role == cb::UnitId::EG || p.role == cb::UnitId::OG;
  in.indoor_paired = p.has_key[(int)cb::UnitId::Outdoor];
  in.maint_by_event = cb_modes_maintenance_by_event();
  in.ap_auto = cb_setup_ap_auto();
  in.own_pass = cb_prov_has_own_web_pass();
  return in;
}

// ---- R29: one gate for both servers ------------------------------------------------------------------------------

namespace {
struct Route {
  esp_err_t (*fn)(httpd_req_t *);
  bool plain;
};
Route routes[56];  // 24 handlers per server at most (max_uri_handlers), two servers
int route_count = 0;
httpd_handle_t plain_server = nullptr;
bool https_on = false;
SemaphoreHandle_t web_lock = nullptr;

esp_err_t refuse_plain(httpd_req_t *req) {
  httpd_resp_set_status(req, "403 Forbidden");
  httpd_resp_set_type(req, "application/json");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_sendstr(req, "{\"ok\":false,\"message\":\"Bitte die Seite mit https:// öffnen\"}");
}

esp_err_t redirect_https(httpd_req_t *req) {
  char host[72], loc[300];
  const char *h = header(req, "Host", host, sizeof host);
  char ip[16];
  snprintf(ip, sizeof ip, "%s", WiFi.localIP().toString().c_str());
  if (!cb::https_location(h, req->uri, ip, loc, sizeof loc)) snprintf(loc, sizeof loc, "https://%s/", ip);
  httpd_resp_set_status(req, "302 Found");  // not 301: a browser would remember it even if HTTPS ever failed
  httpd_resp_set_hdr(req, "Location", loc);
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_send(req, nullptr, 0);
}

esp_err_t gate(httpd_req_t *req) {
  const Route *r = static_cast<const Route *>(req->user_ctx);
  if (r->plain && https_on) {
    char path[64];
    snprintf(path, sizeof path, "%.*s", (int)strcspn(req->uri, "?"), req->uri);
    switch (cb::plain_http_route(cb_setup_from_ap(req), http_method_str((enum http_method)req->method), path)) {
      case cb::PlainHttp::Serve:
        break;
      case cb::PlainHttp::Redirect:
        return redirect_https(req);
      case cb::PlainHttp::Refuse:
        return refuse_plain(req);
    }
  }
  if (xSemaphoreTake(web_lock, pdMS_TO_TICKS(30000)) != pdTRUE) {
    httpd_resp_set_status(req, "503 Service Unavailable");
    return httpd_resp_sendstr(req, "busy\n");
  }
  esp_err_t e = r->fn(req);
  xSemaphoreGive(web_lock);
  return e;
}
}  // namespace

void cb_web_set_plain_server(httpd_handle_t plain, bool https_running) {
  plain_server = plain;
  https_on = https_running;
}

esp_err_t cb_web_register(httpd_handle_t s, const httpd_uri_t *uri) {
  if (!web_lock) web_lock = xSemaphoreCreateMutex();
  if (route_count >= (int)(sizeof routes / sizeof routes[0])) return ESP_ERR_NO_MEM;
  Route *r = &routes[route_count++];
  r->fn = uri->handler;
  r->plain = s == plain_server;
  httpd_uri_t u = *uri;
  u.handler = gate;
  u.user_ctx = r;
  return httpd_register_uri_handler(s, &u);
}

bool cb_http_origin_ok(httpd_req_t *req, bool via_ap) {
  const char *method = http_method_str((enum http_method)req->method);
  char origin[96], site[24], xcb[8], host[96], ip[16];
  snprintf(ip, sizeof ip, "%s", WiFi.localIP().toString().c_str());
  return cb::request_origin_ok(method, header(req, "Origin", origin, sizeof origin),
                               header(req, "Sec-Fetch-Site", site, sizeof site), header(req, "X-ClearBell", xcb, sizeof xcb),
                               header(req, "Host", host, sizeof host), cb_prov().serial, ip, via_ap);
}

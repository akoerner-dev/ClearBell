// cb_http_util.h - device glue for the web-server protections of cb_http_guard.h (VK-06_Webserver_Robustheit).
#pragma once

#include <esp_http_server.h>

#include <cstddef>
#include <cstdint>

#include "cb_access.h"
#include "cb_http_guard.h"

constexpr uint32_t kHttpFormMs = 15000;  // a small form body must be complete within this

// A reader for the request body: two 10-s receive timeouts in a row or total_ms end it (RV-17).
cb::BodyReader cb_http_reader(httpd_req_t *req, uint32_t total_ms);
// The whole body (content_len < cap) into buf, NUL-terminated. False: empty, too long, incomplete or too slow.
bool cb_http_read_body(httpd_req_t *req, char *buf, size_t cap, uint32_t total_ms = kHttpFormMs);
// IPv4 of the client (lwIP byte order), 0 if unknown.
uint32_t cb_http_peer_ipv4(httpd_req_t *req);
// RV-39: may this request change something? Reads Origin, Sec-Fetch-Site, X-ClearBell and Host.
bool cb_http_origin_ok(httpd_req_t *req, bool via_ap);
// RV-45: mode and state for the access matrix (cb_access.h); target_paired is set by the caller where it matters.
cb::AccessInput cb_access_input(httpd_req_t *req);

// R29: every handler is registered through cb_web_register() on both servers (HTTPS 443 and plain HTTP 80).
// The registration wraps the handler in a gate that
//   * serialises all handlers of both servers (they share state - login counters, snapshot, guards - that was
//     written for the single web-server task of before),
//   * on the plain server, while HTTPS runs, serves only the setup access point and POST /pair, redirects reading
//     requests to HTTPS and refuses writing ones (cb_tls_logic.h).
void cb_web_set_plain_server(httpd_handle_t plain, bool https_running);
esp_err_t cb_web_register(httpd_handle_t s, const httpd_uri_t *uri);

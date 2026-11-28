"""ClearBell V0.2 - the status page from the PC (port step 8). Called through cb.py:

    python tools/cb.py status AU-1                  summary of the unit's status page
    python tools/cb.py status IN-1 --json           the raw /status.json
    python tools/cb.py ton-hochladen IN-1 ring datei.wav   replace a tone (unit must be in maintenance mode)
    python tools/cb.py anlage-zeigen --passwort IN-1      show the device password (for the browser login)
    python tools/cb.py update IN-1 [datei.bin] [--aelter] firmware update (maintenance; default: own signed build)

Every command takes --ip <address> if the .local name does not resolve (the IP is in the console: "net").

Login: user "clearbell", password = the unit's device password from the installation file (never in the
repository). HTTP Digest (Python's urllib does it out of the box), so the password does not cross the WiFi.

HTTPS (R29): the units have their own self-signed certificate. The tools do not trust any CA for it - they compare
the certificate's SHA-256 with "zertifikat_sha256" of the unit in the installation file (written by
`cb.py fingerabdruck <port> --name <unit>`). Without a stored value the first connection stores it (and says so).
"""

import hashlib
import http.client
import json
import ssl
import sys
import urllib.error
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import provisionieren as prov  # noqa: E402  (installation file access)

USER = "clearbell"
HOSTS = {"aussen": "clearbell-aussen.local", "eg": "clearbell-eg.local", "og": "clearbell-og.local"}


def _unit(name: str) -> dict:
    data = prov._load()
    if name not in data["einheiten"]:
        raise SystemExit(f"unit {name} not in the installation file ({', '.join(data['einheiten'])})")
    return data["einheiten"][name]


class _DigestOnce(urllib.request.HTTPDigestAuthHandler):
    """urllib answers every 401 with a new attempt (up to 5) - with a wrong password that is 5 wrong logins in under
    2 s, the unit locks for 30 s and refuses the next call with the right password too (FW-B-20). Here a 401 to a
    request that already carried our login ends the call; only stale=true (nonce expired, password fine) retries."""

    def http_error_401(self, req, fp, code, msg, headers):
        challenge = headers.get("WWW-Authenticate", "")
        if req.get_header("Authorization") and "stale=true" not in challenge.lower():
            return None  # -> HTTPError 401 to the caller
        return super().http_error_401(req, fp, code, msg, headers)


_PIN_UNIT: dict[str, str] = {}  # base URL -> unit name, filled by _base(): whose certificate to expect


def _check_pin(unit: str, der: bytes) -> None:
    """R29: the certificate must be the one recorded for this unit (no CA, no hostname check - only this pin)."""
    got = ":".join(f"{b:02X}" for b in hashlib.sha256(der).digest())
    data = prov._load()
    u = data["einheiten"][unit]
    want = u.get("zertifikat_sha256")
    if want is None:
        u["zertifikat_sha256"] = got
        prov._save(data)
        print(f"{unit}: first HTTPS contact - certificate {got[:23].replace(':', ' ')} stored in the installation file "
              f"(check against the label / console 'cert')")
        return
    if want.upper() != got:
        raise ssl.SSLError(f"{unit}: certificate {got[:23]} does NOT match the stored {want[:23]} - someone in "
                           f"between, or the unit made a new one (then: cb.py fingerabdruck <port> --name {unit})")


def _pinned_handler(unit: str) -> urllib.request.HTTPSHandler:
    ctx = ssl.create_default_context()
    ctx.check_hostname = False
    ctx.verify_mode = ssl.CERT_NONE  # self-signed: the pin below is the check

    class Pinned(http.client.HTTPSConnection):
        def connect(self):
            super().connect()
            _check_pin(unit, self.sock.getpeercert(binary_form=True))

    class Handler(urllib.request.HTTPSHandler):
        def https_open(self, req):
            return self.do_open(Pinned, req, context=ctx)

    return Handler(context=ctx)


def _opener(base: str, password: str) -> urllib.request.OpenerDirector:
    mgr = urllib.request.HTTPPasswordMgrWithDefaultRealm()
    mgr.add_password(None, base, USER, password)
    handlers = [_DigestOnce(mgr)]
    if base.startswith("https://"):
        handlers.append(_pinned_handler(_PIN_UNIT[base]))
    op = urllib.request.build_opener(*handlers)
    op.addheaders.append(("X-ClearBell", "1"))  # writing requests need it (cross-site protection, RV-39)
    return op


def _refused(e: urllib.error.HTTPError) -> str:
    """Message of a refused call, with what to do for the two login answers."""
    body = e.read().decode(errors="replace").strip()
    try:
        body = json.loads(body)["message"]
    except (ValueError, KeyError, TypeError):
        pass
    if e.code == 401:
        return (f"HTTP 401: wrong password - own status-page password? record it with "
                f"cb.py anlage-webpasswort <unit>  (asks for it)  [{body}]")
    if e.code == 429:
        return f"HTTP 429: unit locked for 30 s after wrong passwords - wait, then fix the password  [{body}]"
    return f"refused (HTTP {e.code}): {body}"


def _host(u: dict) -> str:
    # Since step 10a every unit is clearbell-<unit number>.local; the number is in the installation file
    # ("seriennummer", from the label / console "info" MAC). Old fixed names only as fallback.
    return f"clearbell-{u['seriennummer']}.local" if u.get("seriennummer") else HOSTS[u["rolle"]]


def _password(u: dict) -> str:
    # Own status-page password (set on the page or with the console "web-pass"), recorded in the installation file
    # as "webpasswort" by `cb.py anlage-webpasswort`; otherwise the label password.
    return u.get("webpasswort") or u["geraetepasswort"]


def _base(name: str, ip: str | None) -> tuple[str, str]:
    u = _unit(name)
    base = f"https://{ip or _host(u)}"  # R29; port 80 answers reading requests only with a redirect
    _PIN_UNIT[base] = name
    return base, _password(u)


def fetch_status(name: str, ip: str | None = None) -> dict:
    base, pw = _base(name, ip)
    with _opener(base, pw).open(base + "/status.json", timeout=10) as r:
        return json.loads(r.read().decode())


def status(name: str, ip: str | None, raw: bool) -> int:
    try:
        d = fetch_status(name, ip)
    except urllib.error.HTTPError as e:
        print(_refused(e))
        return 1
    except OSError as e:
        print(f"not reachable: {e} - try --ip <address> (console: net)")
        return 1
    if raw:
        print(json.dumps(d, indent=2, ensure_ascii=False))
        return 0
    s = d["system"]
    print(f"{s['name']} ({s['image']}, {s['version']}), mode {s['mode']}, up {s['uptime_s']} s, boot #{s['boot']}, "
          f"last reset: {s['reset_reason']}, time {s['time']}")
    print(f"  heap {s['heap_free']} B (min {s['heap_min']}), slot {s['ota_slot']}, core dump {s['coredump']}, "
          f"selftest {s['selftest']}")
    if s.get("flat_names"):  # FW-B-21: own names of the flats (EG = key at the bottom, OG = top)
        keys = {"EG": "key bottom", "OG": "key top"}
        print("  flats: " + ", ".join(f"{u} ({keys.get(u, '?')}) \"{n}\"" for u, n in s["flat_names"].items()))
    if "radio" in d:
        r = d["radio"]
        print(f"  WiFi {r['wifi']}, RSSI {r['rssi']} dBm, channel {r['channel']}, disconnects {r['disconnects']}")
        p = d["protocol"]
        peers = ", ".join(f"{x['unit']} {'ok' if x['reachable'] else 'UNREACHABLE'}" for x in p["peers"])
        print(f"  peers: {peers}; rings ok {p['rings_ok']} failed {p['rings_failed']}, rate-limited "
              f"{p['rx_rate_limited']}, bad tag {p['rx_bad_tag']}")
    for c in d["touch"]["channels"]:
        print(f"  touch {c['name']}: raw {c['raw']}, baseline {c['baseline']}, {c['delta_percent']:+.1f} %, {c['state']}")
    if "door" in d:
        o = d["door"]
        print(f"  door: ready {o['ready']}, openings since boot {o['openings_since_boot']}, last pulse "
              f"{o['last_pulse_ms']} ms, errors {o['pulse_errors']}")
    lg = d["doorlog"]
    extra = f", indoor-key openings (sum) {lg['indoor_key_openings']}" if "indoor_key_openings" in lg else ""
    print(f"  door log: {len(lg['entries'])} shown of {lg['total']}{extra}")
    for e in lg["entries"][:5]:
        print(f"    {e['time']:22} {e['event']}")
    a = d["audio"]
    files = ", ".join(f"{f['name']} {f.get('seconds', '-')} s" if f["present"] else f"{f['name']} MISSING"
                      for f in a["files"])
    print(f"  audio: volume {a['volume']} %, last {a['last_file']}, files: {files}")
    return 0


def ton_hochladen(name: str, ton: str, wav: str, ip: str | None) -> int:
    base, pw = _base(name, ip)
    body = Path(wav).read_bytes()
    req = urllib.request.Request(f"{base}/ton/{ton}", data=body, method="PUT",
                                 headers={"Content-Type": "audio/wav"})
    try:
        with _opener(base, pw).open(req, timeout=60) as r:
            print(json.loads(r.read().decode())["message"])
            return 0
    except urllib.error.HTTPError as e:
        print(_refused(e))
        return 1


def update(name: str, image: str, ip: str | None, older: bool = False) -> int:
    """Uploads a firmware image (unit must be in maintenance). Same path as the button on the status page.
    Since port step 10d only signed files are accepted (cb.py signieren); older=True allows a lower version."""
    base, pw = _base(name, ip)
    req = urllib.request.Request(f"{base}/update" + ("?older=1" if older else ""), data=Path(image).read_bytes(),
                                 method="PUT",
                                 headers={"Content-Type": "application/octet-stream"})
    try:
        with _opener(base, pw).open(req, timeout=180) as r:
            print(json.loads(r.read().decode())["message"])
            return 0
    except urllib.error.HTTPError as e:
        print(_refused(e))
        return 1


def passwort(name: str) -> int:
    u = _unit(name)
    own = f"  (own password: {u['webpasswort']})" if u.get("webpasswort") else ""
    print(f"{name}: https://{_host(u)}/  user {USER}  label password {u['geraetepasswort']}{own}")
    return 0

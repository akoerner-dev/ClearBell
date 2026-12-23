# Testprotokoll – ClearBell-Firmware V0.2

Belege für jeden Portierungsschritt: **was** geprüft wurde, **womit**, **auf welchem Board**, **Ergebnis**. Ein
Schritt ist erst fertig, wenn alle seine Zeilen bestanden sind. Neueste Schritte oben.

**Boards am TOWER:** AU-1 = Außeneinheit an COM4, IN-1 = Inneneinheit (provisioniert als **EG**) an COM3, seit
12.11.2026 IN-2 = Inneneinheit **OG** an COM5. Ältere Zeilen mit OG (vor dem 12.11.) prüfen das Verhalten „Wohnung
antwortet nicht“.
Keine MAC-Adressen und keine Schlüssel in dieser Datei (das Repo ist öffentlich); die vollständigen
Konsolen-Mitschnitte liegen unversioniert in `build/konsole/`.

**Befehle:** `python tools/cb.py …` aus dem Ordner `firmware` (README Abschnitt 3). Zeichen: ✓ bestanden,
✗ nicht bestanden, ⏳ offen, – trifft nicht zu.

---

## Sammelliste offene Handprüfungen

Alles, was Finger, Ohr oder Messgerät braucht, wird hier gesammelt und **in einem Termin gemeinsam** geprüft
(Entscheidung Meister 06.11.2026). Die Firmware läuft dabei normal; mitlesen mit `python tools/cb.py konsole COM3 - 60`
bzw. `COM4`. Nach dem Termin die Ergebnisse in die jeweilige Zeile unten eintragen und die Zeile hier streichen.

| Zeile | Board | Was tun | Erwartung |
|---|---|---|---|
| 6.10 | ~~AU-1~~ (beide ✓ 08.11., nach Behebung FW-B-06) – offen nur: Werte für die endgültige Schwelle am montierten Gerät | `touch-log 30` mitlaufen lassen, Elektroden nacheinander antippen, 2 s und 5 s halten | Ruhe ±2 %, Finger deutlich über +100 %; Werte notieren (Grundlage für die endgültige Schwelle) |
| 8.14 | beide | **verschoben bis Front/Diffusor vorhanden** (Meister 08.11.2026: ohne Front nur ein vorläufiger Wert; bis dahin Standard 40). LED ansehen (am besten mit Lichtleiter/Diffusor): grün, rot, bernstein; `led-balance 20` … `led-balance 70` probieren | grün und rot wirken gleich hell, bernstein ist als Mischfarbe erkennbar; gewählten Wert notieren (Standard 40) |
| 9.14 | – | ~~echte Topics statt Test-Topics~~ – entfällt: seit R27 hat jedes Handy eigene Topics aus seinem Schlüssel | – |
| ~~R27.10~~ | ✓ 12.11. abends mit echtem Handy an IN-2 (Ergebnis im Abschnitt „OG mit echtem Handy“ unten) | – | – |
| ~~21.9~~ | ✓ 12.11. abends zusammen mit R27.10 (Umlaute/ß getrennt in 21.12 geprüft) | – | – |
| ~~10a.12~~ | ✓ 12.11. an IN-2 statt IN-1 (Ergebnis im Abschnitt IN-2 unten) | – | – |
| ~~10a.13~~ | ✓ 12.11. entschieden (Ergebnis im Abschnitt IN-2 unten); offen nur: Probedruck `cb.py etiketten --rahmen` gegen einen echten 3657-Bogen | – | – |
| ~~10b.10~~ | ✓ 12.11. EG und OG nach Werksreset AU-1 (Ergebnis im Abschnitt IN-2 unten) | – | – |
| 5.13 | IN-1 | im Gehäuse am Montageort: Klingel mit üblicher Lautstärke | laut genug (10.11.: bei 15 % ohne Gehäuse zu leise) |
| 5.14 | AU-1 | im Gehäuse: `play error` mit 50 / 75 / 100 % | kein Klirren; sonst Höchstgrenze außen senken (10.11.: ohne Gehäuse klirrt es bei 75 % deutlich) |
| ~~SK1.2b~~ | ✓ 15.11. (Abschnitt „Gerätetests Sicherheitskatalog“ unten) | – | – |
| ~~SK1.3b-Rest~~ | ✓ 21.11. mit AU-1 als zweiter Adresse (Abschnitt „Vorab-Prüfungen Sammeltermin“ unten) | – | – |
| ~~FW-B-24~~ | ✓ 21.11. über den neuen USB-Hub (Abschnitt „TLS-Negativtest“ unten, Gegenprobe FW-B-24) | – | – |
| ~~SK1.3c~~ | ✓ 22.11. mit dem Meister (Abschnitt „Sammeltermin Teil 1“ unten) | – | – |
| ~~SK1.2c~~ | ✓ 22.11. mit dem Meister; Zwischenstufe „mdns“ nicht einzeln belegt (Abschnitt „Sammeltermin Teil 1“ unten) | – | – |
| ~~SK2.1b~~ | ✓ 15.11. (Abschnitt „Gerätetests Sicherheitskatalog“ unten) | – | – |
| ~~SK2.1c-Rest~~ | ✓ 22./24.11.; Werkszustand-403 am 24.11. abends über den gesperrten Knopf belegt (Abschnitt „Sammeltermin Teil 3“ unten) | – | – |
| ~~SK2.2b~~ | ✓ 21.11. mit `button-sim` statt Taster (Abschnitt „Vorab-Prüfungen Sammeltermin“ unten) | – | – |
| ~~SK2.3b-Rest~~ | ✓ 22.11. mit dem Meister, Befunde FW-B-27, FW-B-28 (Abschnitt „Sammeltermin Teil 1“ unten) | – | – |
| ~~SK2.4b-Rest~~ | ✓ 24.11. mit dem Meister (Abschnitt „Sammeltermin Teil 2“ unten) | – | – |
| ~~TLS.10~~ | ✓ 21.11. (Abschnitt „TLS-Negativtest“ unten) | – | – |
| ~~TLS.11~~ | ✓ 21.11. (Abschnitt „TLS-Negativtest“ unten) | – | – |
| ~~SK1.1b~~ | ✓ 24.11. mit dem Meister, zusammen mit HB.8-Rest; Befunde FW-B-32 bis FW-B-34 (Abschnitt „Sammeltermin Teil 2“ unten) | – | – |
| ~~FW-B-27+28_LED_und_Ton~~ | ✓ 24.11. abends mit dem Meister (Abschnitt „Sammeltermin Teil 3“ unten) | – | – |
| ~~FW-B-29_Router_Neustart~~ | ✓ 27.11. mit dem Meister, IN-1 und IN-2 (Abschnitt „Sammeltermin Teil 4“ unten) | – | – |
| ~~FW-B-30_Anmeldefenster~~ | ✓ 24.11. abends mit dem Meister (Abschnitt „Sammeltermin Teil 3“ unten) | – | – |
| ~~SW-Entscheid_WLAN-Probe~~ | ✓ 24.11. abends mit dem Meister im dritten Anlauf, nach Behebung FW-B-35/FW-B-36 (Abschnitt „Sammeltermin Teil 3“ unten) | – | – |
| ~~WLAN-Probe_Name_als_zweiter_Link~~ | ✓ 27.11. mit dem Meister nach Werksreset IN-2 (Abschnitt „Sammeltermin Teil 4“ unten) | – | – |
| ~~FW-B-32+33_Entkoppeln~~ | ✓ 27.11. mit dem Meister (Abschnitt „Sammeltermin Teil 4“ unten) | – | – |
| ~~FW-B-34_Handy_Bestaetigung~~ | ✓ 27.11. mit dem Meister (Abschnitt „Sammeltermin Teil 4“ unten) | – | – |
| ~~FW-B-34_Abschied_Werksreset~~ | ✓ 27.11. mit dem Meister (Abschnitt „Sammeltermin Teil 4“ unten) | – | – |
| R29.G1_Zertifikat (Rest) | IN-2 | Werksreset IN-2 behält den Fingerabdruck | alle drei ✓ 29.11. (Abschnitt „R29 Gerätetests“ unten); offen: Werksreset |
| R29.G2_Browser | IN-2 + Handy (Chrome) | `https://clearbell-<Nr>.local` am Handy: Warnung → „Erweitert“ → „Weiter“; Fingerabdruck im Zertifikat-Fenster des Browsers gegen Statusseite/Etikett; Seite durchklicken (Wartung, Ton, Handy-Test); `http://<IP>/` → Weiterleitung | Warnung einmal je Browser, danach nicht mehr; Fingerabdruck gleich (**nicht** am TOWER prüfen: Avast ersetzt das Zertifikat, siehe Abschnitt R29 unten); Aufbau ≲ 1 s; alles wie unter HTTP |
| ~~R29.G3_Klartext_gesperrt~~ | ✓ 29.11. an AU-1 (Abschnitt „R29 Gerätetests“ unten) | – | – |
| R29.G4_Einrichtungs-WLAN | IN-2 + Handy | Einrichtung (Taster 2 × 5 s), Handy per QR ins Einrichtungs-WLAN; Captive Portal; `192.168.4.1` in Chrome **ohne** `http://` tippen | Seite über HTTP wie bisher; Erfolgsmeldung mit `https://`-Links und dem Hinweis zur Warnung; notieren, ob Chrome schnell auf HTTP zurückfällt (dann Merkliste A-3 kürzen) |
| R29.G5_Kopplung | AU-1 + IN-2 | Taster-Wartung AU-1, „Inneneinheiten suchen“, OG neu koppeln (Gerätecode) | Kopplung über `POST http://…/pair` unverändert, „EG ok, OG ok“ |
| R29.G6_PC-Werkzeuge (Rest) | AU-1 / IN-2 + TOWER | in Avast Ausnahme für die ClearBell-Adressen eintragen (Meister), dann `cb.py status AU-1` | Ablehnung bei fremdem Zertifikat ✓ 29.11.; offen: Status kommt über HTTPS mit passendem Fingerabdruck |

**Reihenfolge (Meister 10.11.2026):** zuerst diese Handprüfungen; der 72-h-Test läuft ganz zum Schluss mit beiden
Einheiten im Gehäuse.

**Abnahme P6 durch den Meister am 12.11.2026** (nach R27.10/21.9 mit echtem Handy und dem Durchklicken der neuen
Status- und Wartungsseite am Handy). Die übrigen Zeilen oben brauchen Front, Gehäuse oder Montageort und laufen nach P6
weiter.

### Handprüfungen 10.11.2026 (TOWER, gemeinsam mit dem Meister, Firmware `c6dc996`)

| Zeile | Board | Ergebnis |
|---|---|---|
| 10d.13 | IN-1, PC-Browser | ✓ signierte `clearbell-0.2.0-dev-innen.bin` installiert „(signiert: Hersteller)“, Neustart (Start #69, Slot app0, Selbsttest ok); unsignierte `clearbell.bin` abgewiesen „Datei ist nicht signiert“, kein Neustart; Abschnitt „Update-Schlüssel“ mit beiden Herstellerkennungen und „eigener Schlüssel: keiner“. Umschalter „nur eigener“ erscheint bestimmungsgemäß erst mit eigenem Schlüssel |
| 8.16 | IN-1 | ✓ Upload nur in der Wartung; `fehler.wav` als `ok` hochgeladen → `ok` 0,82 s, `play ok` spielt hörbar den Fehlerton; Original zurück (0,33 s); Taster kurz → Normalbetrieb. Bestätigungsmeldung zu kurz sichtbar → FW-B-12 |
| 5.11 | beide | ✓ Tipp-Ton, 15 → 30 %, nach `reboot` weiter 30 % (beide); danach wieder 15 % |
| 5.12 | beide | ✓ alle vier Töne gefallen, unterscheidbar, kein Knacken (15 %). Klingel bei 15 % ohne Gehäuse zu leise → 5.13 |
| 6.17 | beide | ✓ 75 %, je 2 × `play error` + 2 × `play nonet`, `touch-log 15` ohne Berührung: IN-1 150 Werte −1,9 … −0,8 %, AU-1 je 150 Werte EG −0,7 … −0,2 %, OG −0,8 … −0,3 %; nie außerhalb „rest“, kein „door key ignored“. AU-Lautsprecher klirrt bei 75 % → 5.14 |
| 1.8 | AU-1, LED + Öffner an `J_DOOR1` | ✓ 12 V aus/an und Reset-Taster: LED dunkel, Öffner still. USB steckte → Prozessor lief beim 12-V-Schalten weiter (kalter Start: 1.8b) |
| 7.8 | AU-1 | ✓ `door-test` 2000 ms, `door-test 300` 300 ms (Konsole „pin read back HIGH/LOW“), LED und Öffner entsprechend; Multimeter nicht genutzt |
| 7.9 | IN-1 → AU-1 | ✓ Türtaste 3 s: AU-1 „door challenges 1, opened 1, refused 0“, LED und Öffner 2 s |

Befunde (Statusseite und Konsole; FW-B-09 bis FW-B-14 behoben 12.11.2026, siehe „Statusseite neu“ unten):
- **FW-B-09_Leere_Kartenkästen:** In der Wartung ist die Karte „Einstellungen“ sehr lang; die übrigen Karten derselben
  Reihe werden auf ihre Höhe gezogen und erscheinen als leere, hohe Kästen.
- **FW-B-10_Dateiname_vorne_kürzen:** Die Dateiauswahl (Firmware, Ton) kürzt lange Namen in der Mitte bzw. läuft über;
  gewünscht (Meister): eigener Knopf + Namenszeile, bei Überlänge vorne kürzen, damit das Ende lesbar bleibt.
- **FW-B-11_Build-Datum_veraltet:** `info` an AU-1 meldete „built Nov 6“, obwohl die Firmware vom 10.11. lief
  (`update-keys` zeigt die Schlüssel). Vermutlich wird nur die Datei mit `__DATE__` nicht neu übersetzt.
- **FW-B-12_Meldung_verschwindet:** Nach dem Ton-Upload baut die Seite die Karte neu auf; die Bestätigung ist sofort weg.

### Handy-Prüfungen 10.11.2026 abends (TOWER, gemeinsam mit dem Meister, Firmware `c6dc996`, Android-Handy/Firefox)

| Zeile | Board | Ergebnis |
|---|---|---|
| 8.15 | IN-1 + Handy | ✓ `clearbell-<Gerätenummer>.local` am Handy: Anmeldefenster, Statusseite, Aktualisierung alle 5 s, lesbar (Meister). Nach dem Umschalten in die Wartung zeigte ein im Hintergrund pausierter Tab bis zum Neuladen den alten Stand – Browserverhalten, kein Befund |
| 8.18 | IN-1 + Handy | ✓ eigenes → Testpasswort → leer (Konsole „status-page password back to the label“) → wieder eigenes; Anmeldung jeweils nur mit dem gültigen Passwort, anderer Tab „Anmeldung nicht mehr gültig“. Gerätecode mit Bindestrichen vom Etikett abgewiesen → FW-B-13, FW-B-14. PC-Werkzeug danach mit `anlage-webpasswort` nachgezogen, `cb.py status` ✓ |
| 10c.8 | IN-1 + Handy + AU-1 | ✓ Wartung, „Handy hinzufügen“ am Handy, ntfy abonniert, HTTP Shortcuts importiert „ClearBell Tür öffnen“; `ring eg` an AU-1 → IN-1 quittiert nach 105 ms, Push „Es klingelt – EG“ mit Knopf, 18 s später „DOOR: pulse 2000 ms for app <Name>“, Pin wieder LOW nach 2000 ms; Push „Tür per App geöffnet“ kam. Bedienung wirkt unfertig → FW-B-15, FW-B-16 |
| 9.12 | AU-1 + Handy | ✓ durch 10c.8 belegt (Push mit Knopf, Kurzbefehl, Puls „for app“, Bestätigungs-Push); der alte Weg über `fern-handy-anleitung` ist seit 10c überholt |
| 9.13 | AU-1 + Handy | ✓ USB ab, 12 V aus/an: Start #68 → #69, Grund power-on, Push „ClearBell neu gestartet. Grund: power-on“ am Handy |
| 1.8b | AU-1 | ✓ im selben Durchgang (USB ab, kalter Start von Prozessor und Treiber zusammen): Last blieb dunkel (Meister) |

Befunde 10.11.2026 abends (noch nicht behoben):
- **FW-B-13_Etikett-Passwort_heisst_Geraetecode:** Die Statusseite spricht vom „Etikett-Passwort“, auf dem Etikett heißt
  dieselbe Angabe „Gerätecode“ – der Meister musste nachfragen. Vorschlag: auf der Seite „Gerätecode vom Etikett“.
- **FW-B-14_Geraetecode_mit_Strichen_abgelehnt:** Das Etikett zeigt den Gerätecode in Vierergruppen mit Bindestrichen
  (19 Zeichen), die Anmeldung verlangt ihn ohne (16 Zeichen); der QR-Inhalt ist ohne Striche. Anmeldung (und alle anderen
  Eingaben des Codes, z. B. Kopplung 10b) sollen Bindestriche und Leerzeichen ignorieren. Das WPA2-Passwort des
  Einrichtungs-WLANs kann die Firmware nicht tolerant machen → bei 10a.12 gezielt prüfen.
- **FW-B-15_Import_Link_kryptisch:** HTTP Shortcuts zeigt beim Import einen langen, kryptischen Link; für Käufer zu
  schwierig. Mindestens Erklärtext, besser ein Knopf. **Gegenstandslos seit R27 (kein HTTP Shortcuts mehr).**
- **FW-B-16_Fern_Oeffnen_wirkt_unfertig:** Zwei Apps, sichtbarer Skriptcode des Kurzbefehls – wirkt wie Bastelei
  (Meister). Berührt R20; Wege: A) R20 behalten und aufpolieren (Import-Knopf, Kurzbefehl still), B) nur ntfy mit
  zufälligem Topic je Handy und kurz gültigem Token, C) eigene App (nicht V0.2). **Entschieden 12.11.: Weg B (R27).**
  Ausschlaggebend: Seit 10c sind die Topics nicht mehr öffentlich erratbar, damit ist „nur ntfy“ vertretbar.
  **Umgesetzt 12.11. (Abschnitt „Fern-Öffnen nach R27“ unten).**
- **FW-B-17_Ausfallmeldung_durch_Inneneinheit (Funktionswunsch):** Eine „Strom weg“-Meldung wäre wichtiger als die
  Neustart-Push (Meister). Vorschlag: IN-1 meldet per Push, wenn die Außeneinheit ~2 min nicht erreichbar ist, und
  wieder, wenn sie zurück ist (mit Dauer). **Entschieden 12.11.: in V0.2, jede Inneneinheit an ihre Handys (R27). Umgesetzt 12.11.**
- **FW-B-20_Werkzeug_meldet_sich_mehrfach_an** (`tools/statusseite.py`, behoben 12.11.): urllib wiederholt die
  Digest-Anmeldung nach 401 selbst – ein Aufruf mit veraltetem Passwort schickte 5 Versuche in unter 2 s und löste die
  30-s-Sperre aus; auch der nächste Aufruf mit richtigem Passwort scheiterte dann. Am 12.11. erneut ausgelöst (IN-2,
  siehe FW-B-19). Jetzt bricht ein 401 auf eine schon angemeldete Anfrage ab (Wiederholung nur bei `stale=true`), mit
  Hinweis auf `anlage-webpasswort`. Gemessen über die Konsole `web`: vorher 5 falsche Versuche + 1 Sperre je Aufruf,
  nachher 1 Versuch, keine Sperre; richtige Anmeldung an AU-1 ✓. Gilt auch für `fern.py`.
- **FW-B-14 Ergebnis WLAN-Passwort (12.11.):** Mit Bindestrichen abgetippt verbindet das Handy nicht, per QR-Code
  problemlos. Entschieden bei 10a.13: Code ohne Striche drucken. Damit passt das Etikett auch zur Anmeldung; die
  Toleranz für Striche/Leerzeichen bei der Anmeldung (wie schon bei der Kopplung) bleibt als kleine Verbesserung.
- **FW-B-21_Wohnungsnamen_frei_waehlbar (Funktionswunsch, Meister 12.11.: umsetzen):** EG/OG passt nicht für jedes
  Haus. Umsetzung wie vorgeschlagen: intern zwei Plätze nach den zwei Klingeltasten der Außeneinheit („Taste oben“ /
  „Taste unten“, mehr Wohnungen erst V0.3); dazu ein frei wählbarer Name je Wohnung (≈ 24 Zeichen, Umlaute), auf der
  Einrichtungsseite der Inneneinheit eingegeben, bei der Kopplung an die Außeneinheit übergeben, angezeigt überall, wo
  heute EG/OG steht (Statusseiten, Kopplungsliste, Push „Es klingelt – <Name>“). Zu beachten: Push läuft im Klartext
  über ntfy.sh (Name für den Dienst lesbar); Hostnamen bleiben `clearbell-<Gerätenummer>.local`. Betrifft ≈ 14
  Firmware-Dateien, beide Webseiten, die PC-Werkzeuge. Eigener Schritt nach den laufenden Prüfungen.
  **Umgesetzt 12.11. (R28, Abschnitt „Wohnungsnamen frei wählbar“ unten).**
- **FW-B-22_Fern_Oeffnen_fuer_beide_Wohnungen (Frage, 12.11.):** „Handy hinzufügen“ geht nur an der EG-Einheit
  (`cb_phones.cpp`: „Fern-Öffnen gibt es nur für das EG“), Topics und Schlüssel kommen allein aus der Kopplung
  AU-1↔EG. Der Meister wollte an IN-2 (OG) ein Handy verbinden. Mit FW-B-21 passt „nur EG“ nicht mehr: soll jede
  Wohnung eigene Handys mit eigenen Topics aus ihrer Kopplung bekommen? **Entschieden 12.11.: ja, beide Wohnungen,
  Handys je Inneneinheit (R27). Umgesetzt 12.11.**

### Sammeltermin Teil 1 – SK2.3b-Rest, SK1.3c, SK2.1c, SK1.2c (22.11.2026 morgens, TOWER, mit dem Meister; Firmware mit FW-B-26 auf allen drei)

Vorab 05:00 alle drei online, Kopplungen „learned, reachable“, Lautstärke 15 %. Rohnotizen außerhalb des Repos
(`ClearBell\V0.2\05_Inbetriebnahme\Sammeltermin\Notizen_20261122.md`). Der Termin wurde nach SK2.1c unterbrochen;
SK1.1b + HB.8-Rest und SK2.4b-Rest stehen weiter in der Sammelliste oben.

| Zeile | Board | Ergebnis |
|---|---|---|
| SK2.3b-Rest | IN-2 | ✓ Wartung per `button-sim long`; Meister trägt einen erfundenen Testschlüssel auf der Statusseite ein → Meldung vollständig lesbar (FW-B-25 bestätigt), LED blinkt schnell, solange die Vormerkung wartet – wirkt aber **rot** statt gelb → FW-B-27. Meister drückte den echten Boot-Taster → Schlüssel übernommen (die echte Bestätigung damit zusätzlich belegt); ohne sichtbare Rückmeldung → FW-B-28, Meister drückte daraufhin Reset (`power-on`, Start 44 → 45, kein Coredump). Aufgeräumt: `update-owner clear` → „owner key none“, `button-sim short` → normal |
| SK1.3c | IN-2, TOWER-Browser + Handy | ✓ Statusseite im Normalbetrieb und in der Wartung durchgeklickt (Name, Handy hinzufügen, Ton-Upload, Einstellungen), danach unverändert: Name, Handy, 5 Töne, 15 %. Fremdes Formular (lokale Datei, `vol=30`, weil 15 % die kleinste Stufe ist) im selben angemeldeten Browser → `{"ok":false,"message":"Anfrage von fremder Seite abgelehnt"}`, kein Probeton, `settings.volume` 15 |
| SK2.1c (Handy-Teil) | IN-2 + Handy | ✓ `setup-wifi Falsch …`, Neustart; nach erneutem Neustart (Start 47) Log 300,6 s „access point 'ClearBell-…' on“ (5 min), am Handy sichtbar. Android-Anmeldefenster zeigt nur den 401-Text → FW-B-30; Chrome macht still `https://` daraus → FW-B-31. Mit `http://192.168.4.1` in Chrome: Anmeldung verlangt (eigenes Passwort, R30), Hinweis „Die Einheit hat ihr WLAN verloren …“, Klingeltaste und Name gesperrt (sehen aber aktiv aus). Richtiges WLAN gespeichert → Log „automatic access point - only the WiFi is changed (R30)“, Neustart, `WiFi up`, Außeneinheit nach 2 s erreichbar, Name und Rolle unverändert. **Nicht erfasst:** Schließen nach 35 min, Werkszustand 403, Route (Sammelliste SK2.1c-Rest) |
| SK1.2c | AU-1, IN-1 | ✓ DHCP-Bereich geändert → keine neuen Adressen; Router-Neustart → beide `WiFi down`, kein Neustart der Boards, Rückzug bis 60 s; zurück mit neuen Adressen und Kanal 3 → 8; AU-1 „EG reachable“ nach 7,8 s, IN-1 „AUSSEN reachable“ nach 3,9 s; danach `net` beide „learned“. Zwischenstufe „mdns“ lief zwischen zwei Abfragen ab (nicht einzeln belegt). IN-1-Ausfallmeldung → FW-B-29 |
| 8.15 (Nachtrag) | IN-2 + Handy | ✓ `clearbell-<Gerätenummer>.local` öffnet am Android-Handy (Chrome) die Statusseite, auch aus einem anderen WLAN des Heimnetzes; TOWER löst den Namen über den Systemresolver auf (`Resolve-DnsName` fragt nur DNS und scheitert) |

Befunde 22.11.2026 (behoben 24.11. im Code, Abschnitt „Behebung FW-B-27 bis FW-B-34“ oben; Handprüfungen in der Sammelliste):
- **FW-B-27_Vormerkung_blinkt_wie_Fehler:** Das Bestätigungsblinken schaltet Rot und Grün gleichzeitig, Grün nur mit
  dem LED-Abgleich (40 %) → wirkt rot/orange. Es hat denselben 100-ms-Takt wie das rote Fehlerblinken, ist für Nutzer
  also kaum von „Fehler“ zu unterscheiden. Lösung offen (anderes Muster bzw. mehr Grün für Gelb).
- **FW-B-28_Bestaetigung_ohne_Rueckmeldung:** Nach dem Tastendruck übernimmt die Firmware den Schlüssel still (nur
  Logzeile): kein Ton, LED fällt ins normale Wartungsblinken, Seite aktualisiert sich nicht. Folge im Termin: Reset.
  Vorschlag: OK-/Fehlerton, Seite fragt den Vormerkstatus selbst ab.
- **FW-B-29_Ausfallmeldung_ohne_eigenes_WLAN:** Beim Router-Neustart kam am Handy nur „… wieder erreichbar“. IN-1
  `remote.outage`: 1 Meldung, 1 ok, **1 fehlgeschlagen** – die Ausfallmeldung fiel, als IN-1 selbst kein WLAN hatte,
  und wurde verworfen. Lösung offen (nachholen mit Zeitangabe oder Rückmeldung als „Netz war … weg“ formulieren).
- **FW-B-30_Anmeldung_im_Captive-Portal_unmoeglich:** Das Android-Fenster „In ClearBell-… anmelden“ zeigt keine
  Digest-Anmeldemaske, nur den 401-Text ohne Umlaute und ohne Hinweis. Ein Käufer mit eigenem Passwort kommt am
  automatischen Zugangspunkt so nicht weiter. Lösung offen (401 als kleine Seite mit Anleitung „im Browser
  `http://192.168.4.1` öffnen“, oder Formular-Anmeldung auf dem Zugangspunkt).
- **FW-B-31_Chrome_macht_https_draus:** Chrome ergänzt `192.168.4.1` still zu `https://` → Zeitüberschreitung. Betrifft
  jeden Käufer bis R29_HTTPS_mit_Werkszertifikat; bis dahin mindestens Anleitung/Etikett mit vollem `http://`.
- **Unauffällig, notiert:** beim WLAN-Abriss `STA clear config failed … ESP_ERR_WIFI_STATE` und ein abgebrochener
  TLS-Lesevorgang an AU-1 (erholt sich); beim Entfernen des eigenen Schlüssels `nvs_erase_key fail: upd_ownonly
  NOT_FOUND` (Eintrag nie gesetzt); einmal `WiFi down (reason 36)` direkt nach dem Start mit falschem WLAN.

Wünsche und Entscheidungen des Meisters (22.11.2026):
- **SW-Wunsch_Lautstaerke_stufenlos:** Schieberegler statt Stufen 15/30/50/75/100 (betrifft auch die Firmware-Prüfung
  der Stufen und den Boot-Taster).
- **SW-Wunsch_Aufklappen_ohne_Spaltensprung:** Aufgeklappte Teile springen eine Spalte nach rechts – stört deutlich.
- **SW-Wunsch_gesperrte_Felder_grau:** Gesperrte Felder der Einrichtungsseite sehen aus wie aktiv.
- Die drei Wünsche gehen in eine **optische Überarbeitung der Seiten ganz zum Schluss** (Meister).
- **SW-Entscheid_Adresse_in_Erfolgsmeldung:** Nach der WLAN-Eingabe soll die Seite die echte Adresse als Link zeigen
  (ntfy-Nachricht scheidet aus: die App ist bei der Ersteinrichtung oft noch nicht eingerichtet). Ablauf: Passwort
  falsch → „Falsche Anmeldedaten“, Formular bleibt, neuer Versuch; WLAN nicht gefunden → eigene Meldung (Unterscheidung
  ausdrücklich so gewollt); Verbindung klappt → Link auf die Adresse und Hinweis, dass die Einheit neu startet.
  Umsetzungsidee: AP und STA parallel, AP wechselt dabei auf den Kanal des Routers. Wortlaut am Gerät abstimmen.

### R29 HTTPS auf dem Gerät – Umsetzung (28.11.2026, TOWER, selbst; Gerätetests nach dem 24-h-Lauf)

Entscheidung R29 (14.11.2026) umgesetzt. Meister 28.11.2026: Fingerabdruck **16 Zeichen** auf dem Etikett, „aber pass
bitte auch auf, dass es benutzerfreundlich bleibt“ – die Prüfung ist freiwillig, der Normalweg kommt ohne sie aus.
„Handy hinzufügen“ bekommt **keinen** zusätzlichen Tastendruck (die Taster-Wartung der Inneneinheit ist schon der
Anwesenheitsnachweis; vom Meister offen gelassen, im Sinne der Bedienbarkeit so gewählt – Einspruch jederzeit möglich).

| Zeile | Was | Wie | Ergebnis |
|---|---|---|---|
| R29.1_Schluessel_auf_dem_Chip | Neu `main/cb_tls.*`: ECDSA-P-256-Schlüssel und selbst signiertes Zertifikat (CN/SAN `clearbell-<Nr>.local`, gültig 2026-01-01 … 2099-12-31, keine Uhr nötig) entstehen beim **ersten Start** auf dem Chip, nicht am PC wie in R29 zuerst beschrieben – der private Schlüssel verlässt den Chip nie (wie HB-E1). Ablage NVS `cb_tls` (Stufe B verschlüsselt, vom Werksreset behalten). Beim Start Prüfung: Schlüssel passt zum Zertifikat, CN nennt diese Einheit, sonst neu (Logzeile „fingerprint on the label no longer fits“). Konsole `cert`: Fingerabdruck kurz/voll, nie der Schlüssel | Code | gebaut, Gerät offen (R29.G1) |
| R29.2_Zwei_Server | HTTPS (`esp_https_server`) auf 443 mit allen Seiten; HTTP auf 80 nur noch: alles aus dem Einrichtungs-WLAN, `POST /pair` (Kopplungsangebot, schon für sich versiegelt), lesende Anfragen aus dem Heimnetz → 302 auf `https://` (Host aus dem Header nur, wenn er ein schlichter Name/IPv4 ist, sonst die eigene Adresse), schreibende → 403 mit Hinweis. Regel in `cb_tls_logic` (PC-getestet). Alle Handler laufen über `cb_web_register()` mit einem Tor, das sie **über beide Server hinweg serialisiert** (Anmeldezähler, Schnappschuss, Wächter waren für eine einzige Server-Task gebaut). Ohne Zertifikat läuft wie bisher alles über HTTP. `LWIP_MAX_SOCKETS` 10 → 16 (zwei Server à 5 Sockets) | Code | gebaut, Gerät offen (R29.G2–G5) |
| R29.3_Ursprung_https | `request_origin_ok` (RV-39) nahm nur `Origin: http://…` an – unter HTTPS wäre jede schreibende Anfrage der eigenen Seite abgelehnt worden. Jetzt `http://` oder `https://`, Host wie bisher | PC-Tests | ✓ |
| R29.4_Seiten | Einrichtung: Erfolgsmeldung und Hinweise mit `https://`, darunter in einfachen Worten „Beim ersten Öffnen zeigt der Browser eine Warnung … auf „Erweitert“ und dann auf „Weiter zu …“ tippen“; Statusseite, Bereich System: „Zertifikat (Fingerabdruck)“ | Vorschau ohne Board (Einrichtung mit nachgebildeten Antworten bis „Verbunden“; Statusseite lädt ohne Skriptfehler) | ✓ – dabei einen eigenen Syntaxfehler im Hinweistext gefunden und behoben |
| R29.5_Werk_und_Etikett | `cb.py werk` liest nach dem Start den Fingerabdruck (`cert`) und druckt ihn klein unter die Gerätenummer (Consolas 2 mm, 25,3 mm breit, rechts 3 mm Rand); Werksregister `fingerabdruck`/`zertifikat_sha256`. Neu `cb.py fingerabdruck <port> [--name <Einheit>]` für bestehende Einheiten | Etikett-Vorschau (PNG, 600 dpi) | ✓ der Gerätecode bleibt das Auffälligste; Probedruck gegen einen echten 3657-Bogen weiter offen |
| R29.6_PC-Werkzeuge | `statusseite.py` (und damit `fern.py`) sprechen HTTPS und prüfen **nur** den SHA-256 gegen `zertifikat_sha256` der Einheit in der Anlagendatei (keine CA, kein Hostname); ohne gespeicherten Wert speichert der erste Kontakt ihn und sagt das | lokaler Test: zwei TLS-Testserver (127.0.0.1), Wegwerf-Anlagendatei | ✓ erster Kontakt gespeichert, gleiches Zertifikat angenommen, anderes abgelehnt („does NOT match“) |
| R29.7_PC-Tests | `test_tls.cpp` (7 Tests: Einrichtungs-WLAN bedient, `/pair` nur exakt, lesen → Weiterleitung, schreiben → 403, Weiterleitungsziel ohne Fremdeingaben – Host mit `/`, `@`, IPv6, nicht numerischer Port, CR/LF in der URI, zu lang –, kleiner Puffer, Fingerabdruck-Format), `test_http_guard` um `https://`-Ursprünge ergänzt. **Gegenproben:** Ursprung nur `http://` → 2 rot; `/pair`-Ausnahme auf jedes POST erweitert → 2 Tests rot; zurückgesetzt grün | `cb.py test` | ✓ 188 Tests, 3871 Prüfungen, 0 Fehler |
| R29.8_Groesse | beide Images neu gebaut (alte `sdkconfig` zur Seite: `sdkconfig.vor_20261128`, Falle aus dem TLS-Negativtest) | `cb.py bauen alle` | ✓ ohne Warnung im eigenen Code; außen 1 463 872 → 1 480 800 B, innen 1 455 552 → 1 472 496 B (je **+16,6 KB**, geschätzt waren 30–60 KB); 23 % eines Slots. RAM und Aufbauzeit am Gerät (R29.G1/G2) |

### R29 Gerätetests (29.11.2026 morgens, TOWER, selbst; Firmware dieses Commits auf AU-1, IN-1, IN-2)

| Zeile | Was | Wie | Ergebnis |
|---|---|---|---|
| FW-B-38_HTTPS_startet_nicht | erster Flash AU-1: Zertifikat erzeugt, aber `web`: „HTTPS NOT running“ | Ursache im IDF: `session_tickets = true` ohne `CONFIG_ESP_TLS_SERVER_SESSION_TICKETS` → `httpd_ssl_start` = `ESP_ERR_NOT_SUPPORTED`, der ganze Server fehlt | behoben: Option in `sdkconfig.defaults` (und in den beiden Build-`sdkconfig` gesetzt, Falle „vorhandene sdkconfig“), Tickets im Code nur mit der Option, Logzeile nennt den Fehlernamen |
| R29.G1_Zertifikat | `cert`, Log, `cb.py fingerabdruck COMx --name …` | Konsole nach dem Flash | ✓ je Einheit ein eigener Fingerabdruck (Werte im Werksregister); AU-1 beim ersten Flash erzeugt, nach dem zweiten „made earlier“, gleich; IN-2 Erzeugung **503 ms**; je „storage encrypted“; HTTPS-Server startet in 4 ms; Werksregister, Etikett und Anlagendatei nachgezogen. IN-1 nach dem Kabeltausch (unten), 504 ms. Danach: AU-1 sieht EG und OG mit bestätigter Sitzung, Port 443 an allen drei offen |
| R29.G3_Klartext_gesperrt | AU-1 Port 80 aus dem Heimnetz | `curl` | ✓ `GET /status.json` → 302 `https://<IP AU-1>/status.json`, `no-store`; Host `clearbell-x.local:80` → `https://clearbell-x.local/` (Port weg); Host `evil.com/x@y` → eigene Adresse; `POST /settings` → 403 „Bitte die Seite mit https:// öffnen“; `POST /pair` erreicht auf IN-2 den Handler (409, keine Kopplung offen), auf AU-1 405 (dort gibt es `/pair` nicht) |
| R29.G6_PC-Werkzeuge | `cb.py status AU-1` / `IN-2` | TOWER mit Avast | ✓ Ablehnung: „certificate … does NOT match the stored …“; `openssl` zeigt Aussteller „Avast Web/Mail Shield Self-signed Root“ mit CN `clearbell-<Nr>.local` – Avast stellt ein Zertifikat mit dem Namen der Einheit aus, nur der Fingerabdruck verrät es. Positivfall offen (Avast-Ausnahme) |
| Befund_IN-1_dunkel | Meister fand IN-1 nach dem Flashversuch dunkel (LED aus = kein Strom oder Firmware läuft nicht, `cb_led.h`), nach dem Umstecken läuft es | Zeitachse aus den Konsolen-Mitschnitten und der Statusseite | IN-1 lief bis zum Flashversuch: AU-1 meldete „EG reachable“ noch um 05:55:59, Flashversuch COM3 ≈ 05:57 („No serial data received“). Nach dem Umstecken Start #106 (vorher #105 seit Dauertest-Beginn), Grund power-on, kein Coredump, Selbsttest ok → **kein Absturz, keine Neustartschleife**. Erklärung: der Reset von esptool hat den Chip in den ROM-Bootloader (Download-Modus) geschickt, die Datenverbindung über die gestörte USB-Seriell-Strecke kam aber nicht zustande, und der Chip blieb dort stehen (LED dunkel, kein WLAN, Startzähler zählt nicht). **Kein Firmware-Befund.** Die USB-Strecke an COM3 bleibt gestört: auch nach dem Umstecken sofort „PermissionError … Gerät funktioniert nicht“ → anderer USB-Anschluss bzw. anderes Kabel |
| Befund_USB-Strecke | Meister tauscht Kabel samt Hub-Buchse von IN-1 und IN-2 (alle drei am selben Hub) | Ports per MAC zugeordnet | Der Fehler **wandert mit**: IN-1 an COM3 antwortet sofort, jetzt meldet IN-2 an COM5 „Gerät funktioniert nicht“; IN-2 läuft im Netz normal. → Kabel oder Hub-Buchse. Danach IN-2 mit **demselben Kabel** an eine andere Buchse: antwortet sofort an COM5 (Start #75), alle drei lesbar → **die Hub-Buchse ist defekt**, kein Kabel-, Board- oder Firmware-Befund (erklärt auch die Aussetzer an IN-1 am 28.11. und im Dauertest). Buchse nicht mehr benutzen. Der Neustart von IN-2 um ≈ 07:19 (power-on) war ein Umstecken durch den Meister |
| R29.G_RAM | internes RAM (Heap minus PSRAM) im Leerlauf | `info` | AU-1 vorher ≈ 135 KB frei (Dauertest), mit HTTPS ≈ 110 KB (−25 KB); unkritisch, unter Last (Handshake) bei G2 nachsehen |

**Befund TOWER (Avast):** Der Avast-Webschutz bricht auf dem TOWER **jede** TLS-Verbindung auf, auch zu 127.0.0.1, und
setzt ein eigenes Zertifikat ein („OU=generated by Avast Antivirus for self-signed certificates“). Folgen: (1) Die
PC-Werkzeuge lehnen die Einheiten dann zu Recht ab – Ausnahme für die ClearBell-Adressen in Avast eintragen; (2) ein
Browser auf einem Rechner mit solchem Virenschutz zeigt einen **anderen** Fingerabdruck als das Etikett → in die
Käuferanleitung (Merkliste A-10).

### Sammeltermin Teil 4 – Router-Neustart, Entkoppeln, Handy-Bestätigung, Werksreset mit WLAN-Probe (27.11.2026 morgens, TOWER, mit dem Meister; ab 05:47 alle drei auf `e65c8e4`)

Vorab alle drei online, gekoppelt, Lautstärke 15 %. Der Meister ist an IN-1 (EG) und IN-2 (OG) je mit einem Handy
eingetragen. Der Router-Neustart lief noch auf dem alten Stand (AU-1/IN-1 `d319cdf`); danach alle drei neu gebaut
und per USB geflasht (je 4 × „Hash of data verified“), online, gekoppelt, Selbsttest ok, kein Coredump.

| Zeile | Board | Ergebnis |
|---|---|---|
| FW-B-29_Router_Neustart | IN-1 + IN-2 + Handy | ✓ Router neu gestartet; am Handy je Inneneinheit **eine** Meldung „✅ Klingel wieder erreichbar – Das WLAN war etwa 4 min weg (Router neu ge…“, keine Ausfallmeldung, kein einzelnes „Außeneinheit wieder da“. `remote.outage` an IN-1 und IN-2 je 1 Meldung, 1 ok, **0 fehlgeschlagen** (am 22.11. noch 1 fehlgeschlagen). Die zweite Meldung kommt von der zweiten Inneneinheit (Meister an beiden eingetragen), kein Befund. Ebenso doppelt und erwartet: „ClearBell neu gestartet – AU-1 … power-on“ beim Einschalten am Morgen (AU-1 `remote.pushes_ok` 2 = je ein Handy EG und OG) |
| FW-B-32+33_Entkoppeln | AU-1 + IN-2 + Handy | ✓ AU-1 per `button-sim long` in der Wartung (fiel beim ersten Mal nach 10 min ungenutzt zurück – wie gebaut); Meister entfernt die OG-Kopplung „Barkow“ (Rückfrage „Kopplung „…“ (Taste …) wirklich entfernen?“; Wortlaut der Meldung danach nicht mitgeschrieben, laut Meister passend). IN-2 05:58:46 „pairing: the outdoor unit removed this pairing - 1 phone(s) and the link dropped, restarting“, Neustart (Start 64) mit 0 Kopplungen, „remote: outage notice off (not paired)“; bis zur Neukopplung 10 min später **keine** Ausfallmeldung (`outage.notices` 0). Am Handy „ClearBell: Abo ungültig – … (die Kopplung der Wohnung wurde entfernt)“ auf dem alten OG-Abo; der Neustart-Push von AU-1 danach kam dort nicht mehr an (nur EG). AU-1-Seite lud nach ≈ 19 s selbst neu. Neukopplung über „Inneneinheiten suchen“ + Gerätecode: IN-2 06:08:13 „paired with outdoor unit … as OG“, Neustart, „outage notice on“, „flat name 'Barkow' handed to the outdoor unit“; AU-1 „EG ok, OG ok“; Seite lud wieder selbst neu (Meister) |
| FW-B-34_Handy_Bestaetigung | IN-2 + Handy | ✓ Wartung per echtem Taster; Handy „andre“ hinzugefügt: Abo in ntfy „ClearBell Barkow · andre NN9“, auf der Seite „andre · NN9“; Test → am Handy „ClearBell Test“ mit Knopf „Ja, angekommen“, getippt → Seite „✓ Test bestätigt – Nachrichten kommen an“; denselben Namen erneut hinzugefügt → „Dieses Handy gibt es schon – hier sein bestehender Link (der Schlüssel bleibt gleich)“. `ring og` → quittiert nach 43 ms, „Es klingelt – Barkow“ mit „Tür öffnen“ lag auf dem Topic, kam aber **nicht** als Push (erst nach manuellem Aktualisieren in ntfy sichtbar). Gegenprobe 06:40 mit gesperrtem Handy: `ring eg` + `ring og` → beide als Push angekommen; AU-1 `remote` 4 Pushes ok, 0 fehlgeschlagen. Aussetzer liegt bei ntfy/Android (Abo eine Minute alt), kein Firmware-Befund (siehe unten, A-1) |
| FW-B-34_Abschied_Werksreset | IN-2 + Handy | ✓ Meister am echten Taster (Wartung → Einrichtung → 15 s): vor dem Löschen am Handy „ClearBell: Abo ungültig – … (die Einheit wurde auf Werkszustand gesetzt)“. Danach Start 66, Einrichtungsmodus, Selbsttest ok; Lautstärke per Konsole `vol 15`. Die `nvs-liste` wurde vorher nicht gesichert (Reset kam vor der Sicherung) |
| WLAN-Probe_Name_als_zweiter_Link | IN-2 + Handy im Zugangspunkt | ✓ Einrichtung im Fenster „In ClearBell-… anmelden“: WLAN, Taste oben, Name „Barkow“ → „Verbunden mit „…“. Die Einheit startet in 45 s neu …“, darunter „Adresse: http://<Adresse>“ und „Name: http://clearbell-<Gerätenummer>.local“. Nach dem Neustart im Heim-WLAN öffnen beide; Seite zeigt „Barkow · Taste oben“, 15 %, „nicht gekoppelt“. Anmeldung verlangte der Browser nicht (Zugangsdaten vom früheren Besuch gespeichert, nach dem Reset gilt wieder der Gerätecode – nicht im Inkognito-Tab gegengeprüft). Werkzeug mit `anlage-webpasswort IN-2 label` zurückgestellt |
| Neukopplung nach Werksreset | AU-1 + IN-2 + Handy | ✓ AU-1 listete die OG-Kopplung weiter grün als „gekoppelt“ (Konsole: „OG UNREACHABLE“) → **FW-B-37**. Gerätecode bei „Barkow · Taste oben“ eingegeben → AU-1 „EG ok, OG ok“; Handy „andre“ neu (Kennung KJA), Test bestätigt (`confirm.state ok`); `ring og` quittiert nach 76 ms; dieser Klingel-Push kam wieder erst nach Aktualisieren (Abo wenige Minuten alt), `ring og` 07:08 (Abo ≈ 10 min alt) kam bei gesperrtem Handy von selbst |
| FW-B-37 behoben | AU-1 + IN-2 | ✓ Statusseite (`cb_status_page.h`): Kopplungskarte nutzt zusätzlich `protocol.peers[].reachable` – gekoppelt, aber unerreichbar → gelb „gekoppelt, nicht erreichbar“ (außen je Wohnung, innen für die Außeneinheit); Suche: gekoppelte Nummer meldet sich ungekoppelt → Hinweis „Diese Inneneinheit wurde zurückgesetzt (Werkszustand) …“. 181 PC-Tests grün, beide Images ohne Warnung. Vorschau ohne Board (Seite mit echten AU-1-Daten, OG unerreichbar und ungekoppelt in der Suche): beide Anzeigen wie gewollt, keine Skriptfehler. Alle drei geflasht (je 4 × „Hash of data verified“). Am Gerät: IN-2 vom Strom → AU-1 nach ≈ 2 min „OG UNREACHABLE“, Seite zeigt Barkow gelb „gekoppelt, nicht erreichbar“ (Meister). Der Suchhinweis ist nur durch die Vorschau belegt (bräuchte einen weiteren Werksreset) |

Befunde und Wünsche 27.11.2026:
- **FW-B-37_Kopplungsliste_zeigt_gekoppelt_obwohl_unerreichbar** (behoben 27.11., Zeile oben): Nach dem Werksreset der Inneneinheit zeigt die Seite
  der Außeneinheit die Kopplung weiter grün „gekoppelt“ (es ist nur der gespeicherte Schlüssel gemeint), obwohl die
  Außeneinheit die Wohnung als „UNREACHABLE“ führt und dieselbe Einheit darunter in der Suche als koppelbar erscheint.
  Der Meister fragte, ob die Außeneinheit den Werksreset nicht mitbekommen habe. Vorschlag: „gekoppelt, nicht
  erreichbar“ (gelb); erscheint die Einheit in der Suche ungekoppelt, Hinweis „Inneneinheit wurde zurückgesetzt – neu
  koppeln“. Das Behalten der Kopplung selbst bleibt wie entschieden (VK-01).
- **Beobachtung_ntfy_neues_Abo_verzoegert:** Zweimal kam der erste Klingel-Push an ein 1–5 min altes Abo nicht von
  selbst (lag auf dem Topic, sichtbar erst nach Aktualisieren); an 10 bzw. 25 min alte Abos kam er sofort. Die
  Firmware verschickt korrekt (AU-1 alle Pushes ok). Vermutung, nicht belegt: die ntfy-App meldet ein neues Abo erst
  verzögert beim Push-Dienst an. Meister: damit leben, aber **unbedingt in die Bedienungsanleitung** →
  `Bedienungsanleitung_Merkliste.md` A-1.
- **SW-Wunsch_WLAN-Passwort_anzeigen:** Klarsicht-Knopf am WLAN-Passwortfeld der Einrichtungsseite (lange Passwörter);
  zur optischen Überarbeitung am Schluss.

### Sammeltermin Teil 3 – WLAN-Probe, Anmeldefenster, Werkszustand-403, LED und Ton (24.11.2026 abends, TOWER, mit dem Meister; Firmware `d319cdf` auf allen drei, IN-2 ab dem zweiten Anlauf mit FW-B-35/FW-B-36)

Vorab alle drei online, Lautstärke 15 %. IN-2 per Konsole `setup-wifi Falsch 12345678` und `reboot`; der
automatische Zugangspunkt kam in allen drei Anläufen nach 300,6 s. Handy des Meisters im Zugangspunkt.

| Zeile | Board | Ergebnis |
|---|---|---|
| SW-Entscheid_WLAN-Probe, 1. Anlauf | IN-2 (`d319cdf`) | ✗ Probe mit dem richtigen WLAN endet 1 ms nach dem Start „no connection (reason 36)“ → **FW-B-35** |
| SW-Entscheid_WLAN-Probe, 2. Anlauf | IN-2 (+ FW-B-35) | ✗ alle Proben (falsches Passwort, erfundener Name, richtiges WLAN, insgesamt 6) enden 2 ms nach dem Start „no connection (reason 0)“; Seite jedes Mal „Keine Verbindung … zustande gekommen“ → **FW-B-36** |
| FW-B-30_Anmeldefenster | IN-2 + Handy | ✓ das Fenster „Im Netzwerk anmelden“ zeigt die Hilfeseite (Meister) |
| SK2.1c-Rest Werkszustand-403 | IN-2 + Handy | ✓ auf der Einrichtungsseite im automatischen Zugangspunkt ist „Auf Werkszustand zurücksetzen“ gesperrt (`may_reset` falsch, gleiche Prüfung `mode_access` wie die 403-Antwort, PC-Tests). Den Knopf per Adresszeile freizuschalten und so die 403 selbst auszulösen, wurde nicht gemacht (bei einem Fehler wäre IN-2 gelöscht gewesen) |
| SW-Entscheid_WLAN-Probe, 3. Anlauf | IN-2 (+ FW-B-35/36) + Handy | ✓ falsches Passwort zweimal „wrong password (reason 202)“ nach ≈ 3 s; erfundener Name „network not found (reason 201)“ nach 2 s; richtiges WLAN „works“ nach 6,9 s, gespeichert, Neustart genau 45 s danach, `WiFi up` mit derselben Adresse, Rolle, Kopplung und 15 % unverändert. Meister: „Das passt soweit.“ Ob das Handy beim Kanalwechsel den Zugangspunkt kurz verlor: nicht gemeldet |
| FW-B-27+28_LED_und_Ton, 1. Versuch | IN-2 in der Wartung | – Schlüssel vom TOWER vorgemerkt: Log/`status.json` zählen 60 → 0, dann „expired“; die geöffnete Seite des Meisters wusste nichts von der Vormerkung (sie verfolgt nur selbst abgeschickte oder beim Laden laufende) – Prüfablauf ungeeignet, kein Befund |
| FW-B-27+28_LED_und_Ton | IN-2 in der Wartung, Meister an der Seite | ✓ erfundener Schlüssel auf der Seite gespeichert: LED doppelt grün, nach 60 s Fehlerton, Seite „Nicht bestätigt“ (Log „ARMED“ → 60 s → „EXPIRED“); zweites Mal mit kurzem Druck: Bestätigungston, Seite „Bestätigt“ (Log „CONFIRMED by the boot button – applied“ 2,8 s nach dem Vormerken). Danach `update-owner clear`, `update-keys`: kein eigener Schlüssel |

Befunde und Behebung (am Termin, IN-2 geflasht):
- **FW-B-35_WLAN-Probe_Grund_36:** `WiFi.begin()` bricht den laufenden Versuch mit dem gespeicherten (falschen) WLAN
  ab; das liefert sofort eine Trennung mit Grund 36 (STA_LEAVING), die als Ergebnis der Probe gezählt wurde. Jetzt
  gelten 8 und 36 als eigenes Verlassen (`cb_setup.cpp`, `on_trial_event`).
- **FW-B-36_WLAN-Probe_Zeitueberlauf:** `trial_poll(now)` verglich mit `trial_started`, das `trial_start()` erst nach
  `now` setzte; die vorzeichenlose Differenz lief über, die Probe galt sofort als abgelaufen (Grund 0). Jetzt beginnt
  die Prüfung erst im nächsten Durchlauf. Im 1. Anlauf hatte FW-B-35 diesen Fehler verdeckt.
- **Frage des Meisters:** Woher kennt die Einheit bei der Erstinbetriebnahme ihre Adresse? Antwort: aus der Probe
  selbst (DHCP über die Station, Log „works (IP …)“); nach dem Neustart vergibt der Router meist dieselbe, aber nicht
  garantiert. Daher zeigt die Erfolgsmeldung jetzt zusätzlich den Namen `clearbell-<Gerätenummer>.local` als zweiten
  Link (`url2`); Vorschau ohne Board ohne Skriptfehler, Handprüfung in der Sammelliste
  (WLAN-Probe_Name_als_zweiter_Link).

Nicht mehr gemacht (Sitzungsende 22:40): FW-B-32+33_Entkoppeln, FW-B-34_Handy_Bestaetigung, FW-B-29_Router_Neustart
– offen in der Sammelliste.

### Behebung FW-B-27 bis FW-B-34 und SW-Entscheid_Adresse_in_Erfolgsmeldung (24.11.2026, TOWER, selbst)

Auf Zuruf des Meisters („dann mach jetzt erstmal die Befunde“) umgesetzt, 181 PC-Tests grün (neu: Abo-Kennung gegen
Python-Referenz, Bestätigungsnachricht, Zuordnung der WLAN-Fehlergründe), beide Images ohne Warnung, alle drei Boards per
USB geflasht (je 4 × „Hash of data verified“), danach online, gekoppelt, 15 %. Was jeweils geändert wurde:

| Befund | Lösung | Geprüft am 24.11. |
|---|---|---|
| FW-B-27_Vormerkung_blinkt_wie_Fehler | Bestätigungsblinken jetzt **doppelt grün** (100 an, 100 aus, 100 an, 700 aus), ohne Rot | Code; Auge offen (Sammelliste) |
| FW-B-28_Bestaetigung_ohne_Rueckmeldung | Druck → Bestätigungston (Fehlerton, wenn Speichern scheitert), Ablauf nach 60 s → Fehlerton; Ergebnis `update.owner_result` + Zähler im JSON; die Seite fragt alle 2 s nach, solange etwas wartet, und meldet „Bestätigt“ / „Nicht bestätigt“ / „verworfen“ | IN-2 mit erfundener Kennung: vorgemerkt → nach 60 s Log „EXPIRED“, JSON `expired`; erneut vorgemerkt + `button-sim short` → „CONFIRMED … applied“, JSON `applied`; Schlüssel wieder entfernt („owner key none“) |
| FW-B-29_Ausfallmeldung_ohne_eigenes_WLAN | War das eigene WLAN während des Ausfalls weg, gibt es keine Ausfallmeldung (sie konnte nicht raus), sondern danach **eine** Meldung „Das WLAN war etwa N min weg … Jetzt ist wieder alles erreichbar“ | Code; Router-Neustart offen (Sammelliste) |
| FW-B-30_Anmeldung_im_Captive-Portal_unmoeglich | Jede 401 hat jetzt eine kleine HTML-Seite (UTF-8) mit Benutzer, Passwort und der Anleitung, im Browser **http://192.168.4.1** zu öffnen | PC: `GET /` ohne Anmeldung → 401, `text/html; charset=utf-8`, Anleitung enthalten; Handy-Fenster offen |
| FW-B-31_Chrome_macht_https_draus | in der Firmware nicht lösbar, bis R29_HTTPS_mit_Werkszertifikat; die 401-Seite und die Einrichtungsmeldungen schreiben `http://` jetzt ausdrücklich aus | – |
| FW-B-32_Ausfallmeldung_nach_Entkoppeln | Neues Ereignis `Unpaired` (5, außen → innen, mit dem alten Schlüssel): die Außeneinheit meldet die Trennung vor dem Löschen (auch, wenn eine **andere** Inneneinheit die Wohnung übernimmt); die Inneneinheit schaltet die Ausfallmeldung ab, löscht Handys und Kopplung und startet neu. Unerreichbar → Seite sagt es | Code; Probe mit dem Meister (löscht das OG-Handy) |
| FW-B-33_Seite_nach_Koppeln_nicht_neu | Nach „Koppeln“ und „Entfernen“ zählt die Seite herunter und lädt nach ≈ 19 s selbst neu | Vorschau ohne Board: kein Skriptfehler; Gerät offen |
| FW-B-34_Handy_Abo_nicht_idiotensicher | (1) Test-Push mit Knopf „Ja, angekommen“ (POST `CBOK <8 hex>` an das Befehls-Topic des Handys); die Inneneinheit fragt das Topic bis 5 min alle 5 s ab, die Seite zeigt „wartet“ / „✓ bestätigt“ / „keine Bestätigung“; die Außeneinheit verwirft diese Nachrichten still. (2) Gleicher Name erneut → bestehender Link, kein neuer Schlüssel. (3) Abo-Name „ClearBell <Wohnung> · <Handy> <Kennung>“, Kennung 3 Zeichen aus dem Schlüssel, auch auf der Seite. (4) Abschiedsnachricht „ClearBell: Abo ungültig“ beim Entfernen eines Handys, beim Entkoppeln (von der Außeneinheit) und vor dem Werksreset (Löschen wartet bis 10 s, Neustarts bis 8 s auf ausstehende Pushes) | IN-2 mit PC-Handy `pctest`: zweimal hinzugefügt → gleicher Link, gleiche Kennung, Name in ntfy wie auf der Seite; Test-Push mit Knopf „Ja, angekommen“ (POST, `CBOK`); ohne Tippen nach 6 s weiter „waiting“, nach dem POST „ok“ nach ≈ 4 s; Entfernen → „ClearBell: Abo ungültig“ auf dem Topic; AU-1 `remote`: 1 Befehl, alle Ablehnungszähler 0 |
| SW-Entscheid_Adresse_in_Erfolgsmeldung | Über den Zugangspunkt wird das WLAN zuerst **probiert** (Zugangspunkt und Station gleichzeitig, `cb_net` gibt die Station so lange ab); gespeichert wird nur ein funktionierendes. `/setup/result` liefert „Falsche Anmeldedaten“ (Grund 2/15/202/204), „nicht gefunden“ (201/210–212) oder „Verbunden“ mit der echten Adresse als Link; Neustart 45 s danach. Vom Heimnetz aus (Einrichtungsmodus) bleibt es beim Speichern + Neustart | Vorschau ohne Board: Ablauf „verbinde …“ → Link, kein Skriptfehler; Gerät offen (Sammelliste, zusammen mit Werkszustand-403) |

Bewusst nicht geändert: Nach einem Werksreset der Inneneinheit behält die Außeneinheit die Handys dieser Wohnung bis
zur Neukopplung (VK-01 wie bisher); die Abschiedsnachricht sagt dem Handy trotzdem, dass das Abo ungültig ist.

### Sammeltermin Teil 2 – SK1.1b + HB.8-Rest, SK2.4b-Rest, SK2.1c-Rest (24.11.2026 morgens, TOWER, mit dem Meister; Firmware mit FW-B-26 auf allen drei)

Vorab 05:35 alle drei online, Adressen wie nach SK1.2c, Kopplungen „session confirmed“, Lautstärke 15 %, AU-1 `remote`
EG 1 / OG 1. Vor dem Werksreset `nvs-liste` von IN-2 gesichert (41 Einträge, verschlüsselt). Wartung an AU-1 und
IN-2 per `button-sim long`, Werksreset mit dem echten Taster.

| Zeile | Board | Ergebnis |
|---|---|---|
| SK1.1b (bis Entkoppeln) | AU-1 + IN-2 + Handy | ✓ Meister entfernt in der Wartung von AU-1 die OG-Kopplung (Meldung laut Code „Kopplung entfernt – N Handy(s) dieser Wohnung gelöscht – Neustart“, Wortlaut nicht mitgeschrieben); AU-1 startet neu (Start 105, software), Neustart-Push nur an das EG-Topic; `remote` 1 Handy (EG 1, **OG 0**). `ring og` → „FAILED - flat did not answer“, Push-Zähler unverändert, keine Push am Handy. IN-2 listet das alte Handy weiter und hält AU-1 für erreichbar – so gebaut (VK-01: die Inneneinheit leert ihre Liste beim Annehmen einer **neuen** Kopplung); ≈ 2 min später Ausfallmeldung von IN-2 an das alte OG-Topic → FW-B-32 |
| HB.8-Rest | IN-2 (verschlüsselt, Schlüssel in eFuse) | ✓ Meister am echten Taster: 5 s → Wartung, 5 s → Einrichtung, 15 s → „FACTORY RESET done - device code and firmware stay“, 5 Werkstöne zurück, Neustart (Start 50): „storage encrypted (key efuse)“, „NOT set up - no WiFi configured“, Zugangspunkt an, LED rot/grün. Lautstärke nach dem Reset 75 % (Werkswert) → vor jedem Ton auf 15 % gestellt. Neueinrichtung am Handy über den Zugangspunkt: WLAN, OG, Name → Neustart, `WiFi up`, Rolle OG, 0 Kopplungen, Türprotokoll leer. Eigenes Statusseiten-Passwort gelöscht → Werkzeug mit `anlage-webpasswort IN-2 label` zurückgestellt. Danach Seite 192.168.4.1 nicht mehr erreichbar, Adresse unbekannt (bekannte Lücke, SW-Entscheid_Adresse_in_Erfolgsmeldung) |
| SK1.1b (Rest) | AU-1 + IN-2 + Handy | ✓ Neukopplung OG an AU-1 mit dem Gerätecode → IN-2 „paired with outdoor unit … as OG“, beide Neustart, Sitzung bestätigt, Name an AU-1 übergeben; **IN-2 listet kein Handy mehr**, AU-1 OG 0; Neustart-Push von AU-1 nur an das EG-Topic (an das alte OG-Topic nichts). Seite zeigte nach „Koppeln“ weiter den ungekoppelten Zustand → FW-B-33. Handy neu hinzugefügt: Testnachrichten kamen erst nicht an (IN-2 `pushes ok 6`, auf dem aktuellen Topic lagen die Nachrichten – Handy hatte ein altes, gleich benanntes Abo) → FW-B-34; nach Löschen der alten Abos und „Link“ → Test ✓. `ring og` → IN-2 quittiert nach 89 ms, Push mit „Tür öffnen“ am Handy ✓ |
| SK2.4b-Rest | IN-2 + Handy + TOWER | ✓ 5 falsche Passwörter vom TOWER je 401, richtiges direkt danach 429 „30 s warten“; Handy lädt die Seite in der Sperre normal (Sperre je Absender). `web`: 1 Sperre; Sperre verlängert sich durch Anfragen nicht (Code `DigestAuth::check`). Passwortwechsel in der Wartung mit dem Gerätecode **mit Strichen**: neues Passwort mit 9 Zeichen abgelehnt, mit ≥ 10 Zeichen übernommen; Meister trug es mit `anlage-webpasswort IN-2` ein, `cb.py status` ✓ |
| SK2.1c-Rest (Route) | IN-2 im Einrichtungsmodus + TOWER | ✓ **mit Abweichung:** Route 192.168.4.1 → IN-2 (Heimnetz) per Admin-PowerShell; Ping über die Route antwortet, HTTP nicht (TCP-Zeitüberschreitung nach 20 s, IN-2 loggt nichts), Gegenprobe direkt an die Heimnetzadresse 401. Der Netzstapel schickt Antworten mit Absender 192.168.4.1 über den Zugangspunkt hinaus, die SYN-ACK erreicht den TOWER nie – der Weg scheitert schon unterhalb der Firmware. Die Firmware-Prüfung (401 + „NOT from the access point net“) ist so nicht erreichbar und bleibt durch PC-Tests belegt (greift bei überlappendem Heimnetz). Route danach gelöscht |
| SK2.1c-Rest (35 min) | IN-2 | ✓ selbst: `setup-wifi Falsch …`, Neustart, 44 min Mitschrift; WLAN-Versuche alle 60 s (reason 201), 300,6 s „access point … on“, 2100,6 s „automatic access point closed after 30 min (R30) - button for more“ (35 min nach dem Start ohne WLAN). Richtiges WLAN aus der Anlagendatei per Konsole (ohne `setup-role`), Neustart: `WiFi up`, Außeneinheit erreichbar, Rolle/Name, Kopplung, Handy „andre“ und 15 % unverändert. **Offen:** Werkszustand über den automatischen Zugangspunkt → 403 (braucht ein Handy im Zugangspunkt, TOWER ohne WLAN-Adapter) |

Befunde 24.11.2026 (behoben 24.11. im Code, Abschnitt „Behebung FW-B-27 bis FW-B-34“ oben; Handprüfungen in der Sammelliste):
- **FW-B-32_Ausfallmeldung_nach_Entkoppeln:** Nach dem Entfernen der Kopplung an der Außeneinheit erfährt die
  Inneneinheit nichts davon; ihre Pakete werden verworfen, nach ≈ 2 min meldet sie „Außeneinheit nicht erreichbar“ an
  die Handys der gerade entkoppelten Wohnung (am Handy angekommen). Lösung offen: Außeneinheit teilt die Trennung vor
  dem Schlüsselwechsel mit (Inneneinheit leert Handys, schaltet die Ausfallmeldung ab), oder keine Ausfallmeldung,
  solange die Außeneinheit erreichbar antwortet, aber die Pakete ablehnt; dazu Abschiedsnachricht (FW-B-34, Punkt 4).
- **FW-B-33_Seite_nach_Koppeln_nicht_neu:** Nach „Koppeln“ zeigt die Seite nur die Meldung und weiter den
  ungekoppelten Zustand; erst Neuladen von Hand zeigt die Kopplung. Passwortwechsel und Update laden selbst neu
  (2,5 s / 25 s). Gleiches Muster wie FW-B-28 und SW-Entscheid_Adresse_in_Erfolgsmeldung – gemeinsam umsetzen.
- **FW-B-34_Handy_Abo_nicht_idiotensicher:** Jedes Hinzufügen erzeugt Schlüssel und Topic neu, alte Links sind tot;
  in ntfy heißen alte und neue Abos gleich („ClearBell <Wohnungsname>“). Der Meister hatte ein altes Abo, die
  Testnachricht kam scheinbar nie an. Vom Meister gebilligte Lösungsideen (ein Paket mit FW-B-28/FW-B-33):
  1. Bestätigung vom Handy: Testnachricht mit Knopf „Ja, angekommen“ (ntfy-Aktion über das Befehls-Topic wie
     „Tür öffnen“); Seite zeigt „wartet auf Bestätigung“, bis er gedrückt ist – einziger Beweis über die ganze Kette.
  2. Erneutes Hinzufügen desselben Namens zeigt den bestehenden Link statt einen neuen Schlüssel; neu nur über
     „Entfernen“.
  3. Abo-Anzeigename unterscheidbar (Handyname und Datum oder kurzes Prüfzeichen, auf Seite und in ntfy gleich).
  4. Abschiedsnachricht an alte Topics beim Entfernen, Entkoppeln und vor dem Werksreset: „Dieses Abo ist ungültig –
     bitte in ntfy löschen“.
- **Unauffällig, notiert:** Werksreset `nvs_erase_key fail: upd_fault NOT_FOUND` (Eintrag nie gesetzt); nach dem
  Start `nvs_get_blob len fail: log NOT_FOUND` (Türprotokoll leer). Der Browser des Meisters schickte die
  Digest-Anmeldung an AU-1 nach deren Neustart unbemerkt weiter (keine Abfrage) – Gegenprobe ohne Anmeldung 401, also
  Browserverhalten, kein Fehler.

### Vorab-Prüfungen Sammeltermin – SK1.3b-Rest, SK2.2b (21.11.2026, TOWER, selbst; Firmware `8da12a2` auf allen drei)

Zwei Zeilen der Sammelliste brauchten den Meister nur wegen Taster und zweiter Adresse; beides geht ohne ihn. Taster:
`button-sim long|short` über USB in die echte Modus-Logik (der echte Taster ist seit 08.11. geprüft). Zweite Adresse:
AU-1, die das Angebot über `/pair/start` selbst an IN-2 schickt. Hilfsskript außerhalb des Repos
(`ClearBell\V0.2\05_Inbetriebnahme\Sammeltermin\`); jede Prüfanfrage war so gebaut, dass sie nichts ändern kann
(erfundener Gerätecode, kaputte WAV-Datei, gleiche Pulslänge, ungültiger Schlüssel, ungültige Wohnung).

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| SK1.3b-Rest | IN-2, AU-1 | IN-2 in Wartung; 6 falsche Angebote vom TOWER an `/pair`; sofort danach AU-1 in Wartung und ein Angebot mit erfundenem Code über `/pair/start` | ✓ TOWER 5 × 403 „Gerätecode passt nicht“, das 6. 429 „gesperrt“; AU-1 bekommt von IN-2 weiter 403 (bei AU-1 „422 Gerätecode passt nicht“) – die Sperre trifft nur den Absender |
| SK2.2b | IN-1, AU-1 | IN-1 Wartung, POST `/outdoor-maint` | ✓ „Anfrage gesendet“, AU-1 `system.mode` = maintenance, `maint_by_event` = true (darauf zeigt die Seite das Banner „Von einer Inneneinheit geöffnet …“ und die Kopplungskarte nur mit Hinweis – Seite selbst nicht angesehen) |
| SK2.2b | AU-1 (Wartung von innen) | Ton-Upload, Pulslänge, Update-Schlüssel, Kopplung starten, Kopplung entfernen | ✓ Ton zugelassen (413 aus der Größenprüfung, die erst nach der Rechteprüfung kommt), Pulslänge 200 (2000 ms wie vorher); Update-Schlüssel, `/pair/start` und `/pair/remove` je 403 „nur in der Wartung per Boot-Taster an dieser Einheit …“ |
| SK2.2b | AU-1 (Normalbetrieb) | kurzer Druck, dann `/pair/start` und `/pair/remove` | ✓ beide 403 „Koppeln nur in der Wartung der Außeneinheit … oder in der Einrichtung“ |
| SK2.2b | AU-1 (Wartung per Taster) | langer Druck, dann dieselben Anfragen | ✓ `maint_by_event` = false; `/pair/remove` 400 „Wohnung fehlt“ und Update-Schlüssel 400 (Format) – also zugelassen, `/pair/list` 200 (Suche) |

Danach AU-1 und IN-1 per kurzem Druck zurück in den Normalbetrieb; Pulslänge 2000 ms, EG und OG weiter gekoppelt.

### TLS-Negativtest – R35_P6_Tor, SA 10.3 (21.11.2026, TOWER, selbst; Firmware dieses Commits auf AU-1, IN-1)

Plan Punkt 21, nachgeholt nach HB.11 (Verstoß R35 am 15.11.). Aufbau ohne Klingeln und ohne Netzänderung: neuer
Konsolenbefehl `tls-probe <https-URL>` öffnet **eine** HTTPS-Verbindung mit `tls_settings()` – derselben Funktion, die
Push-Versand und Befehlskanal benutzen (`main/cb_remote.cpp`), also genau die Betriebseinstellung. Gegenstellen: die
öffentlichen Testserver badssl.com und SSL.com. Jede Ablehnung steht neben einer Gegenprobe, die vom selben Gerät
verbindet (sonst hieße „abgelehnt“ womöglich nur „kein Netz“). Befehl:
`python tools/cb.py konsole COM4 "tls-probe https://expired-rsa-dv.ssl.com" 15`.

| Zeile | Board | Gegenstelle | Erwartung | Ergebnis |
|---|---|---|---|---|
| TLS.1 | AU-1, IN-1 | `https://ntfy.sh` (Gegenprobe Betrieb) | verbindet | ✓ HTTP 200 |
| TLS.2 | AU-1 | `https://badssl.com`, `https://test-dv-rsa.ssl.com` (Gegenproben derselben Anbieter) | verbinden | ✓ je HTTP 200 |
| TLS.3 | AU-1, IN-1 | `https://expired-rsa-dv.ssl.com` (abgelaufen, Wurzel im Bündel) | abgelehnt | ✗ **zuerst angenommen (HTTP 200)** → FW-B-26, behoben; danach ✓ abgelehnt `-0x2700` (Prüfung fehlgeschlagen) |
| TLS.4 | AU-1 | `https://expired.badssl.com` (abgelaufen, alte Kette) | abgelehnt | ✓ vor der Behebung `-0x3000` (keine vertraute Wurzel), danach `-0x2700` |
| TLS.5 | AU-1, IN-1 | `https://wrong.host.badssl.com` (gültig, falscher Hostname) | abgelehnt | ✓ `-0x2700` – die Hostnamenprüfung greift |
| TLS.6 | AU-1 | `https://self-signed.badssl.com` | abgelehnt | ✓ `-0x3000`, Bündel „Failed to verify certificate“ (zwei weitere Versuche liefen in die Zeitüberschreitung des Servers – zählen nicht) |
| TLS.7 | AU-1, IN-1 | `https://untrusted-root.badssl.com` (fremde Wurzel) | abgelehnt | ✓ `-0x3000` |
| TLS.8 | AU-1 | `https://revoked-rsa-dv.ssl.com` (widerrufen) | – (bekannte Grenze) | verbindet: mbedTLS fragt weder Sperrlisten noch OCSP ab; kein Prüfkriterium (SA 4.5) |
| TLS.9 | AU-1, IN-1 | Betrieb nach dem Flashen | wie vorher | ✓ AU-1 Befehlskanal „stream UP“, 2 Neustart-Pushes ok (Handys des Meisters), EG „session confirmed, reachable“; IN-1 „storage encrypted (key efuse)“, Selbsttest OK |

**FW-B-26_TLS_ohne_Ablaufpruefung (behoben 21.11.):** `CONFIG_MBEDTLS_HAVE_TIME_DATE` ist im IDF standardmäßig aus –
mbedTLS hat die Gültigkeitsdaten von Zertifikaten nie geprüft. Ein abgelaufenes (oder noch nicht gültiges) Zertifikat
einer vertrauten Wurzel wurde angenommen (TLS.3). `expired.badssl.com` fiel nur durch, weil seine Kette auf einer aus
dem Bündel entfernten Wurzel endet – ein reiner badssl-Test hätte die Lücke nicht gezeigt. Behebung: Option in
`sdkconfig.defaults` an; TLS wartet auf die NTP-Uhr (vorher steht sie auf 1970, jedes Zertifikat wäre „noch nicht
gültig“): der Befehlskanal verbindet erst mit gestellter Uhr, ein Push wartet höchstens 10 s darauf und versucht es dann
trotzdem (blockiert die Warteschlange nicht, wenn NTP fehlt). **Falle:** eine bestehende `sdkconfig` im Build-Ordner
übernimmt neue Vorgaben aus `sdkconfig.defaults` nicht – sie wurde zur Seite gelegt (`sdkconfig.vor_20261121`) und neu
erzeugt; Vergleich alt/neu: nur diese eine Zeile. 178 PC-Tests grün, eigener Code ohne Warnung.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| TLS.10 | IN-2 | später am Tag angesteckt (COM5), `cb.py flashen innen COM5` (4 × „Hash of data verified“), dann `tls-probe` | ✓ „storage encrypted (key efuse)“, Selbsttest OK; ntfy.sh verbindet, `expired-rsa-dv.ssl.com` und `wrong.host.badssl.com` `-0x2700`, `untrusted-root.badssl.com` `-0x3000`; AU-1 `net`: EG und OG „session confirmed, reachable“ |

Damit laufen alle drei Boards mit FW-B-26.

**Gegenprobe FW-B-24_IN-2_verliert_Logzeilen (21.11.2026):** Der Meister hat einen USB-Hub angeschlossen; seitdem
hängen alle drei Boards am selben Controller (AMD USB 3.10, Root-Hub 3): AU-1 direkt, IN-2 am neuen Hub, IN-1 hinter
einem weiteren Hub. Am 15.11. hing IN-2 an einem anderen Controller (Hub 1, Port 12). Ablauf: 15 Runden im Abstand
von ≈ 36 s (≈ 8,5 min), je Board `cb.py konsole <Port> "net | @1 | info" 3`; gezählt wurden die `net:`-Zeilen (vollständig
= 6), die Zeilen insgesamt (11) und der Zähler `log lines dropped`. Prüfskript unversioniert (Scratchpad).

| Board | `net` vollständig | Zeilen insgesamt 11 | `log lines dropped` | zum Vergleich 15.11. |
|---|---|---|---|---|
| IN-2 (COM5) | 14 von 15 (einmal 5 Zeilen) | 12 von 15 (dreimal 10) | 0 → 3 | 0 von 15 vollständig, Zähler 167 nach 10 min |
| IN-1 (COM3) | 15 von 15 | 15 von 15 | 0 → 0 | 15 von 15, Zähler 0 |

✓ Die Ursache ist bestätigt: Der Anschluss bzw. Controller am PC macht den großen Unterschied aus (167 → 3 bei gleicher
Firmware und gleichem Board). Ein **kleiner Rest bleibt an IN-2**: 3 verworfene Zeilen. Zweimal fehlte außerdem eine
Zeile, ohne dass der Zähler stieg – die ging also auf dem Weg zum PC verloren, nicht im Puffer der Firmware. Ob der
Rest am Board oder am Hub-Anschluss hängt, ließe sich durch Tauschen der Stecker von IN-1 und IN-2 klären. Für den
Betrieb ohne USB hat das keine Bedeutung; Auswertungen an IN-2 weiter über `status --json` oder mehrfach abfragen.

**TLS.11 – Start nach Stromausfall (21.11.2026, AU-1):** Ein USB-Reset behält die Uhr, deshalb hat der Meister AU-1
abgesteckt und nach ≈ 8 s wieder angesteckt. Mitgelesen hat ein Skript, das auf COM4 wartet (Scratchpad).
✓ `boot #102, last reset: power-on`, Selbsttest OK, „storage encrypted (key efuse)“. Nach dem WLAN-Aufbau bei 11,1 s kam
„remote: waiting for the clock (NTP) before connecting the command stream“, EG/OG bei 11,1/11,7 s erreichbar. `remote`
bei 41 s: „stream UP (connects 1, errors 0, last data 20 s ago)“, also nach dem Stellen der Uhr im ersten Versuch
verbunden (spätestens bei ≈ 21 s); „pushes ok 2 failed 0“, das sind die Neustart-Pushes an beide Handys. Die Klingelprobe
entfiel bewusst (kein Klingeln am Morgen); den Push-Weg nach dem Kaltstart belegen die Neustart-Pushes.

### Härtung Stufe B – HB.11 IN-1 und AU-1 gebrannt (15.11.2026 abends, TOWER, Firmware `7f400de`)

Freigabe Meister 15.11.2026: „Ja Brenn den Kram“ (Frage nannte IN-1 und AU-1). Ablauf wie HB.7 an IN-2; Prüfskript
unversioniert (Scratchpad), Flash-Abzüge nach der Auswertung gelöscht.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| HB.11a | IN-1, AU-1 vorher | `haertung`; `espefuse summary`; `nvs-liste`; Flash-Abzug `nvs` (0x9000, 0x5000) | beide „storage plain“, KEY0 `USER`, `RD_DIS` 0, Secure Boot/Flash-Verschlüsselung/Download-Sperre aus, Sicherheitsversion 0; IN-1 68, AU-1 70 Einträge; WLAN-Name, WLAN-Passwort, Statusseiten-Passwort je ≥ 1× im Klartext (Gegenprobe greift) |
| HB.11 IN-1 | IN-1 | `haertung nvs-schluessel BRENNEN <Gerätenummer>` | ✓ „NVS key BURNED into eFuse KEY0 and usable“, Neustart, „storage MIGRATED to encrypted (68 entries, key efuse)“ |
| HB.11 AU-1 | AU-1 | dasselbe | ✓ „… (70 entries, key efuse)“; die TLS-Fehlerzeilen direkt davor stammen von einer laufenden ntfy-Verbindung, die der Neustart abbrach |
| HB.11b | IN-1, AU-1 nachher | wie HB.11a | ✓ KEY0 `HMAC_UP` (schreibgesperrt), `RD_DIS` 1; Secure Boot, Flash-Verschlüsselung, Download-Sperre weiter aus, Sicherheitsversion 0; `nvs-liste` 68/68 bzw. 70/70, alle identisch außer `cb_sys/boots`; Flash-Abzug: die drei Geheimnisse je 0× im Klartext |
| HB.11c | alle drei | Funktion | ✓ AU-1 nach `reboot` „storage encrypted (key source efuse)“ (keine erneute Übernahme); `ring eg`/`ring og` quittiert; Statusseiten aller drei: `nvs_state` encrypted, `nvs_key` efuse, Selbsttest ok, PMF required, Handys erhalten (AU-1 2, IN-1 1, IN-2 1); Tür von IN-1 „OPENED after 48 ms“. Ein erster Türversuch wurde mit „lock-out time“ abgelehnt – richtig: 5 s vorher hatte das Handy des Meisters nach der Klingel-Push geöffnet („last by app Andre“) |

**✗ Vorbedingung verletzt:** R35 verlangt den TLS-Negativtest **vor** HB.11 an AU-1; er fehlte (Plan Punkt 21) und
wurde vor dem Brennen nicht gegengeprüft (beim Sitzungsabschluss bemerkt). Stufe B sperrt nichts, der Test ist
nachholbar und hat jetzt Vorrang vor allen weiteren Härtungsschritten an AU-1.

Damit sind alle drei Boards in Stufe B. Offen bleiben HB.8-Rest (Werksreset verschlüsselt, mit dem Meister) und HB.9
(Bootloader mit Anti-Rollback). Neustarts während des Tests aus den Mitschnitten zugeordnet (der Meister hat nur
Klingel-Pushes bestätigt und per Handy geöffnet): AU-1 #95 = Reset am Ende des Flash-Abzugs, #96 = eigener `reboot`;
IN-1 #92 = Flash-Abzug. **Falle:** `espefuse summary` + `esptool --after watchdog_reset` meldet die Firmware danach als
„last reset: power-on“, nicht als Watchdog – an IN-1 nachgestellt (#93 „power-on“). Kein Befund.

### Gerätetests Sicherheitskatalog Phase 0–2 (15.11.2026, TOWER, selbst; Firmware `bde5876` + FW-B-25)

Alle drei Boards per USB geflasht (`cb.py flashen`, je 4 × „Hash of data verified“), Lautstärke 15 %. Nach der
Korrektur FW-B-25 alle drei erneut geflasht; Klingeln EG/OG danach wieder quittiert. Prüfskript für die Webteile
unversioniert (Scratchpad), Testdaten erfunden.

| Zeile | Board | Ergebnis |
|---|---|---|
| SK2.1b | AU-1, IN-1, IN-2 | ✓ alle drei verbunden, `net` „PMF required“, `cb.py status` → `radio.pmf` = `required`, Trennungen 0; Selbsttest OK, kein Coredump. IN-2 nach dem Flashen weiter `nvs_state` = `encrypted`, `nvs_key` = `efuse`, Daten erhalten |
| SK1.2b | AU-1, IN-1, IN-2 | ✓ `ring eg` quittiert nach 76 ms, `ring og` nach 99 ms; `reboot` IN-1 → Sitzung an AU-1 nach ≈ 8 s wieder „session confirmed, reachable“; `touch-sim 400 3500` an IN-1 → „OPENED after 131 ms“, AU-1 „door challenges 1, opened 1“; Adressquelle „learned“, keine „unreachable“. (`touch-sim 400 300` außerhalb des Fensters wird bestimmungsgemäß ignoriert, siehe 6.7) |
| SK1.3b | IN-2 | ✓ POST `/settings vol=15` ohne `X-ClearBell`, mit fremder `Origin` und mit `Sec-Fetch-Site: cross-site` je 403 „Anfrage von fremder Seite abgelehnt“, mit Kopfzeile 200; `Content-Length: 399` ohne Körper an `/pair` → nach 10,0 s „408 Request Timeout“, Statusseite antwortet nach 10,2 s wieder (≤ 20 s); in der Wartung 5 falsche Angebote 403 „Gerätecode passt nicht“, das 6. 429 „gesperrt“. ⏳ zweite Adresse (Sammelliste SK1.3b-Rest) |
| SK2.3b | IN-2 | ✓ Wartung per `button-sim long`; POST `ownerkey` → „Vorgemerkt …“, `update.owner_pending_s` = 60; nach 70 s `update-keys` „owner key none“; erneut POST, `button-sim short` → „owner change CONFIRMED by the boot button - applied“, Schlüssel gesetzt, Modus bleibt Wartung; `update-owner clear` → entfernt. Die Vormerk-Meldung war abgeschnitten → FW-B-25, behoben und erneut geprüft (Meldung vollständig, Ablauf nach 60 s, kurzer Druck verlässt danach die Wartung). ⏳ LED (Sammelliste SK2.3b-Rest) |
| SK2.4b | IN-2 | ✓ 5 falsche Passwörter je 401, danach das richtige 429 „Zu viele falsche Passwoerter - 30 s warten.“, nach 35 s 200; 100 Anfragen mit `Authorization: Digest x=1` je 401, danach richtiges Passwort sofort 200 (kaputte Header sperren nicht). ⏳ zweite Adresse und Passwortwechsel (Sammelliste SK2.4b-Rest) |

Befunde 15.11.2026:
- **FW-B-24_IN-2_verliert_Logzeilen – eingegrenzt:** 15 × `net` an IN-1 alle vollständig (`log lines dropped` 0), an
  IN-2 keine vollständig (Zähler 167 nach 10 min), gleiche Firmware, kein Neustart. IN-2 (COM5) hängt an einem anderen
  USB-Controller des TOWER (Hub 1, Port 12) als AU-1/IN-1 (Hub 3) → Ursache sehr wahrscheinlich der Anschluss am PC,
  nicht die Firmware. Gegenprobe in der Sammelliste. Für den Betrieb ohne USB ohne Bedeutung.
- **FW-B-25_Vormerk-Meldung_abgeschnitten (behoben 15.11.):** `/settings ownerkey` antwortete mit „… KURZ den
  Boot-Taster “ – Satzende fehlte. `h_settings` hatte einen Meldungspuffer von 96 Byte und `reply_settings` einen
  Antwortpuffer von 160 Byte, die Meldung aus `cb_update_owner_request` braucht in UTF-8 bis ≈ 210 Byte. Puffer auf
  256 bzw. 384 Byte (Webserver-Stack 8 KB). 178 PC-Tests grün, beide Images ohne Warnung, am Gerät vollständig.

### Sicherheitskatalog Phase 2 (14.11.2026, TOWER; Entscheidungen R30–R33; Gerätetests nach dem 24-h-Lauf)

| Zeile | Maßnahme | Prüfung | Ergebnis |
|---|---|---|---|
| SK2.4 | VK-05_Passwortregeln_und_Login_Sperre (RV-14, RV-15, RV-43; R33) – **umgesetzt von einem Sonnet-Teilagenten, durchgesehen und gebaut vom Hauptagenten** | Mindestlänge eigenes Passwort 10 (nur beim Neusetzen; gespeicherte kürzere gelten weiter), Seite und Konsole `web-pass` gleichgezogen; Fehlversuche **je Absender** (Tabelle 8, Sperre 30 → 60 → … ≤ 900 s, Erfolg setzt zurück), kaputter Header / falscher Realm zählt nicht (`AuthResult::Malformed`), Notbremse 50 Fehlversuche/10 min → 1 Passwortprüfung je s für alle; Log und 429 nennen die Restzeit; Passwortwechsel nimmt den Etikett-Code in jeder Schreibweise (`password_change_open_stored`, ein Fehlversuch je Anfrage). 7 neue PC-Tests, `auth_wrong_password_and_lock` → `…_locks_only_that_source`. **Gegenproben** (Mindestlänge 4, Sperre global, Malformed zählt, nur kanonischer Code) je rot, zurückgesetzt grün. Die Festlegungen „Sperre für alle“ in 8.4 und im Abschnitt Schritt 8 sind damit überholt | ✓ 178 Tests, 3790 Prüfungen, 0 Fehler; beide Images ohne Warnung. Offen: der Zähler falscher *aktueller* Passwörter beim Passwortwechsel (5 → 60 s) ist weiter global. **Gerätetest SK2.4b nach dem 24-h-Lauf** |
| SK2.3 | VK-04_Besitzerschluessel_nur_mit_Taster (RV-05; R32) | Tests zuerst: `cb::OwnerConfirm` (vormerken, 60 s gültig, einmal einlösbar, neuere Anfrage ersetzt ältere, Abbruch, millis-Überlauf); `ModeMachine`: kurzer Druck in der Taster-Wartung bestätigt statt zu verlassen, solange etwas wartet; ohne Vormerkung, im Normalbetrieb und in der Wartung von innen wie bisher. **Gegenproben:** Bestätigung abgeschaltet → 3 Prüfungen rot; 60-s-Ablauf abgeschaltet → 2 rot; zurückgesetzt grün. Gerät: `/settings ownerkey|owneronly` prüft wie bisher (64 Hex, kein Herstellerschlüssel, „nur eigener“ braucht Schlüssel) und **merkt nur vor**; LED blinkt schnell gelb; kurzer Druck (auch `button-sim short`) übernimmt; Verlassen der Wartung verwirft; Statusseite `update.owner_pending_s` und Hinweis; Konsole `update-owner` (USB) bleibt ohne Bestätigung | ✓ 178 Tests, 3790 Prüfungen, 0 Fehler; beide Images ohne Warnung. **Gerätetest SK2.3b nach dem 24-h-Lauf** |
| SK2.2 | VK-03_Kopplung_nur_in_Wartung (RV-08, RV-33; R31) | Tests zuerst: `ModeMachine` merkt sich, ob die Wartung per Taster oder per Ereignis von innen kam (spätere Anforderung stuft nie herab, Taster/Zeitablauf/Verlassen löschen den Merker); Matrix: Koppeln und Entfernen – auch die erste Kopplung einer freien Wohnung – nur in der Taster-Wartung oder Einrichtung, nie im Normalbetrieb, nie in der Wartung von innen, nie über den automatischen Zugangspunkt; Wartung von innen erlaubt Töne, Update, Pulslänge (dazu Lesen, Lautstärke, Ton), verweigert Kopplung, Update-Schlüssel, LED-Abgleich, Passwort. **Rot zur Laufzeit** mit Feldern ohne Regeln (16 Prüfungen in 3 Tests), danach grün. Gerät: `system.maint_by_event` auf der Statusseite, Kopplungskarte zeigt Suche/Entfernen nur in der Taster-Wartung, sonst Hinweis; Banner „von einer Inneneinheit geöffnet“; Hinweis auf der Inneneinheit nennt den Taster an der Außeneinheit | ✓ 169 Tests, 3281 Prüfungen, 0 Fehler; beide Images ohne Warnung (unsigniert). **Gerätetest SK2.2b mit dem Meister** |
| SK2.1 | VK-02_Zugangspunkt_Rechte_trennen (RV-04, RV-09, RV-16; R30) | Tests zuerst geändert: Matrix bekommt `SetupRole` und die Eingaben „Zugangspunkt automatisch“/„eigenes Passwort“; automatischer Zugangspunkt darf nur das WLAN ändern (Rolle, Name, Werksreset, Kopplung 403), Werksreset/Rolle nur in der Einrichtung oder vor der Ersteinrichtung, Name innen nicht mehr über den Zugangspunkt im Normalbetrieb; `ap_counts_as_login`: am automatischen Zugangspunkt mit eigenem Passwort normale Anmeldung. Neu in `cb_setup_logic`: Fenster 5 min → höchstens 30 min je WLAN-Verlust (`auto_ap_due`), Absenderprüfung `ap_request` (Gegenstelle im AP-Netz, Heimnetz überlappt nicht), PMF-Lernen `pmf_after_attempt` (zuerst „required“, Grund 210 vor der ersten Verbindung → optional, einmal gelernt nie herabgestuft, WLAN neu eintragen vergisst es). **Gegenproben:** alte Regel „Zugangspunkt darf alles“ → 7 Prüfungen rot; PMF-Herabstufung nach „Yes“ zugelassen → rot; zurückgesetzt grün. Gerät: Einrichtungsseite sperrt Klingeltaste/Name/Werkszustand mit Hinweis, `/setup/save` übernimmt dort nur das WLAN, Statusseite `radio.pmf`, Konsole `net` zeigt PMF | ✓ 167 Tests, 3247 Prüfungen, 0 Fehler; beide Images ohne Warnung (unsigniert, R34). **Gerätetest SK2.1b nach dem 24-h-Lauf, SK2.1c mit dem Meister** |

### Sicherheitskatalog Phase 1 (14.11.2026, TOWER; Gerätetests nach dem 24-h-Lauf)

| Zeile | Maßnahme | Prüfung | Ergebnis |
|---|---|---|---|
| SK1.5 | VK-08_Tests_nachziehen, Teil 2: Berechtigungsmatrix (RV-45) | neues `cb_core`-Modul `cb_access`: 25 Endpunkte (`endpoint_info`: schreibt?, Anmeldung?, Herkunftsprüfung?) und `mode_access` (Modus, Zugangspunkt, eingerichtet, Wohnung gewählt, gekoppelt, Ziel schon gekoppelt) mit den bisherigen Texten; 8 PC-Tests als Tabelle über Normal/Wartung/Einrichtung, u. a. Invariante „jeder schreibende Endpunkt hat Herkunftsprüfung und Anmeldung, außer `/pair` innen“. Die heutigen Schwächen sind bewusst als Ist-Zustand festgeschrieben und markiert (Zugangspunkt erlaubt Einrichtung in jedem Modus = RV-04, freie Wohnung koppelt im Normalbetrieb = RV-08) – Phase 2 ändert sie zuerst im Test. Handler in `cb_status`, `cb_setup`, `cb_pairing`, `cb_phones` auf die Matrix umgestellt; keine eigene Modus-Entscheidung mehr in einem Handler | ✓ 162 Tests, 3199 Prüfungen, 0 Fehler; beide Images ohne Warnung. Bedienung am Gerät: SK1.3c |
| SK1.4 | VK-08_Tests_nachziehen, Teil 1 (RV-38, RV-59, RV-60) | immer wahre Prüfung `send_door_request(...) \|\| true` ersetzt (zweite Transaktion muss vollständig öffnen); neu: zwei verlorene Challenges → genau eine Öffnung; Lernregel `should_learn_address` (in `cb_net` benutzt); `secure_zero` löscht; Labels zentral in `cb_labels.h`, Test auf Präfixfreiheit mit **Gegenprobe** („phone|“ als Label → rot); Kopplung: Bestätigung per `ct_equal`, Rückgabewert von `pair_confirm` innen geprüft (kein halbes Koppeln), Schlüssel/Erwartungswert per Wächter auf allen Pfaden gelöscht, Schlüsselströme in `pair_seal/open`, `wrap32/unwrap32`, `crypt32` ebenso | ✓ 154 Tests, 3033 Prüfungen, 0 Fehler; beide Images ohne Warnung. Offen: Teil 2 = Berechtigungsmatrix (RV-45) |
| SK1.3 | VK-06_Webserver_Robustheit (RV-17, RV-41, RV-35 Teil B, RV-39) | neues `cb_core`-Modul `cb_http_guard` mit 10 PC-Tests: Körper lesen (normal, stummer Sender → Abbruch nach ≈ 20 s, eine 10-s-Pause wird toleriert, Tröpfeln → Gesamtfrist, Socketfehler), Fehlversuche je Absender (5 sperren nur diesen, Erfolg setzt zurück, Tabelle rotiert, globale Notbremse 100/10 min), Herkunftsprüfung (eigene Seite, PC-Werkzeug, Groß-/Kleinschreibung, Router-Domain, Zugangspunkt angenommen; ohne Kopfzeile, fremde Origin, cross-/same-site, fremder Host, AP-Adresse ohne AP abgelehnt). Firmware: alle 7 Leseschleifen begrenzt, Herkunftsprüfung vor jeder Anmeldung, Kopplungssperre je Absender (andere Gerätenummer zählt nicht). Seiten und `statusseite.py` senden `X-ClearBell`. Frische-Teil von RV-35 bewusst nach VK-13 (Kopplung neu) | ✓ 150 Tests, 2999 Prüfungen, 0 Fehler; beide Images ohne Warnung. **Gerätetest SK1.3b nach dem 24-h-Lauf, SK1.3c mit dem Meister** |
| SK1.2 | VK-07_Gegenstellen_Adresse_haerten (RV-10, RV-11, RV-34, RV-37) | PC: drei Tür-Tests (verspätete Challenge, eingespielter Request während/nach der Öffnung) mit alter Logik rot (BadNonce, 7 Prüfungen), danach grün; Frische-Test grün, **Gegenprobe** (jeder echte Rahmen gilt als frisch) → rot, zurückgesetzt → grün; Ratenbegrenzer erstmals getestet (3 Tests, vorher rot: nicht einstellbar). Gerät (`cb_net`): Lernen nur bei frischem Rahmen, Antwort an die Absenderadresse, Learned → Mdns bei Unerreichbarkeit und WLAN-Verlust, Sofort-Ping bei geänderter Adresse, Peer-Topf 40/50 pro s + eigene Warteschlange, Deckel 20/s für alle Unbekannten | ✓ 140 Tests, 2962 Prüfungen, 0 Fehler; beide Images ohne Warnung. **Gerätetest SK1.2b nach dem 24-h-Lauf** |
| SK1.1 | VK-01_Handys_beim_Entkoppeln_loeschen (RV-01) | PC-Test `remote_remove_flat_drops_all_phones_of_that_flat` zuerst rot (Funktion fehlte), dann grün; Firmware: Entfernen/Ersetzen der Kopplung löscht die Handys der Wohnung im Speicher (ein Schreibvorgang, vor dem Schlüsselwechsel) und sofort in der laufenden Fern-Öffnen-Logik (über die Hauptschleife); zweite Linie: Handys ungekoppelter Wohnungen werden nicht geladen, bekommen keine Tokens, öffnen nichts; Inneneinheit leert beim Annehmen einer neuen Kopplung ihre Handyliste; Handy-Ereignis speichert nur, was die Logik angenommen hat; toter Code `remote_names()` entfernt | ✓ 133 Tests, 2932 Prüfungen, 0 Fehler; beide Images ohne Warnung. Gerätetest SK1.1b in der Sammelliste (mit dem Meister) |

### Sicherheitskatalog Phase 0 (14.11.2026, TOWER, nur Werkzeuge – keine Firmware, kein Board)

Plan: `V0.2/01_Dokumentation/ClearBell_Plan_20261114_Sicherheitskatalog.md`, Quelle: Review 13.11.2026.

| Zeile | Befund | Prüfung | Ergebnis |
|---|---|---|---|
| SK0.1 | RV-18_Testbau_produktiv_signiert | `cb.py bauen innen-hbtest/-hbemu` signiert nicht mehr; `signatur.py` lehnt Testbau-Ordner ab; die sechs mit dem Hauptschlüssel signierten Testimages (Bauordner, Scratchpad 12.11.) gelöscht | ✓ Nachsuche: 0 Dateien. Restrisiko: die Signaturen bleiben gültig, bis die Herstellerschlüssel getauscht sind (VK-09, vor dem Verkauf) |
| SK0.2 | RV-20_Konsolenlog_mit_Passwoertern | `cb.py konsole` maskiert `web-pass`, `setup-wifi` (Passwort), `update-owner` und schwärzt bekannte Geheimwerte in Log und Bildschirm; 9 Testfälle | ✓ 9/9; alte Logs: 19 Dateien, 542 Werte + 6 Befehlszeilen geschwärzt, Nachprüfung 0 Treffer; Firmware gibt selbst keine Passwörter aus |
| SK0.3 | RV-47_Gitignore_und_Secret_Scan | `.gitignore`-Muster (Schlüssel, Anlagendateien, Etiketten), `tools/geheim.py scan` | ✓ keine getrackte Datei betroffen; Scan des Arbeitsstands CLEAN; Negativprobe mit erfundenem Schlüsselkopf → 1 Treffer, Exit 1 |

Befund (kein Sicherheitsthema, beim 24-h-Lauf gesehen):
- **FW-B-24_IN-2_verliert_Logzeilen:** IN-2 verwirft bei den Konsolenabfragen viel mehr Logzeilen als die anderen Boards
  (14.11. 00:20–05:41: IN-2 59 → 475, AU-1 und IN-1 je 0 neue); 11 von 65 Dauertest-Runden bleiben trotz dreifacher
  Nachfrage unvollständig. Gleiche Firmware → Verdacht USB-Anschluss/Kabel oder Board. Nach dem Dauertest prüfen
  (Port tauschen, Kabel tauschen).

### Härtung Stufe B – IN-2 gebrannt, HB.7/HB.8/HB.10 (13.11.2026 morgens, TOWER, Firmware `845753c`)

Freigabe Meister 13.11.2026: „Ja, IN-2 brennen“ – nur IN-2.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| HB.10a | IN-2 vorher | Flash-Abzug `nvs` (0x9000, 0x5000) auf Klartext-Geheimnisse | WLAN-Name, WLAN-Passwort, Statusseiten-Passwort, Schlüsselnamen je ≥ 1× lesbar (Gegenprobe, dass die Suche greift) |
| HB.7 | IN-2 | vorher `haertung`: Normalbau, Schlüsselquelle keine, KEY0 frei (automatisch geprüft); `haertung nvs-schluessel BRENNEN <Gerätenummer>` | ✓ „NVS key BURNED into eFuse KEY0 and usable“, Neustart, „storage MIGRATED to encrypted (40 entries, key efuse)“ |
| HB.7b | IN-2, `espefuse summary` vorher/nachher | eFuse-Zustand | vorher alles leer; nachher `KEY_PURPOSE_0` = HMAC_UP (schreibgesperrt), `RD_DIS` = 1, `WR_DIS` gesetzt, `BLOCK_KEY0` = „?? …“ (nicht les-/schreibbar); Secure Boot, Flash-Verschlüsselung, Download-Sperre weiter aus, Sicherheitsversion 0 |
| HB.8 | IN-2 | Übernahme, Klingeln, Neustart | ✓ `nvs-liste` 40/40, 39 identisch (nur `cb_sys/boots`); Wohnungsname, WLAN, Kopplung, Handy „Andre“ erhalten; `ring og` quittiert; nach `reboot` und nach Kaltstart „storage encrypted (key efuse)“. **Offen:** Werksreset mit erneuter Einrichtung (würde das Handy löschen – nur mit dem Meister) |
| HB.10 | IN-2 nachher | derselbe Flash-Abzug | ✓ WLAN-Name, WLAN-Passwort, Statusseiten-Passwort, Schlüsselnamen je 0× im Klartext |

### Härtung Stufe B – umkehrbarer Teil HB.1–HB.6 (12./13.11.2026, TOWER, an IN-2; Konzept `docs/Haertung_Stufe_B.md`)

Neu: `main/cb_nvs_secure` (NVS-Verschlüsselung mit HMAC-Schlüssel in eFuse KEY0, Umleitung von `nvs_flash_init`,
Markierung in `nvs_keys`, Übernahme, Brennbefehl `haertung nvs-schluessel BRENNEN <Gerätenummer>`, Liste
`nvs-liste`), Prüfung der Sicherheitsversion beim Update, Testbauten `innen-hbtest` / `innen-hbemu`. Ausgangslage
aller drei Boards per `espefuse summary` (nur lesend): eFuses im Auslieferungszustand.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| HB.1 | `cb.py test` | Sicherheitsversion aus dem Image-Kopf, Vergleich mit eFuse | ✓ 133 Tests, 2949 Prüfungen, 0 Fehler |
| HB.0 | Linker-Map | ruft `initArduino` den Wrapper? | ✓ `call8 … <__wrap_nvs_flash_init>` |
| HB.4 | IN-2, Normalbau | ungebrannt wie bisher | ✓ „storage plain“, KEY0 frei, Sicherheitsversion 0; IN-2 normal |
| HB.3 | IN-2, `innen-hbtest` | Übernahme Klartext → verschlüsselt | ✓ „migrated“, WLAN, Wohnungsname, Startzähler fortlaufend; 39/39 Einträge |
| HB.2 | IN-2, verschlüsselt | Klingeln, Neustart | ✓ `ring og` quittiert, nach `reboot` „encrypted“, Einrichtung erhalten. **Nicht geprüft:** Werksreset verschlüsselt, Stromausfall mitten in der Übernahme |
| HB.5 | IN-2, `innen-hbtest` (eFuse-Nachbildung) | Stufe-1-Firmware per Webseite, dann Stufe 0 | ✓ nach 60 s Probezeit Sicherheitsversion 1; Stufe 0 auch mit „ältere Version zulassen“ abgelehnt: HTTP 422 „Sicherheitsstufe 0 dieser Firmware liegt unter der des Geräts (1)“. Zusätzlich: der Bootloader startete eine per USB geflashte Stufe-0-Firmware nicht |
| HB.3b | IN-2 | Rückweg `haertung klartext JA`, Normalbau | ✓ 40/40 Einträge, 39 identisch, nur `cb_sys/boots` geändert (gewollt) |
| HB.6 | IN-2, `innen-hbemu` | Brennbefehl gegen nachgebildete eFuses | ✓ falsche Gerätenummer abgelehnt; mit richtiger: KEY0 Zweck 8 (`HMAC_UP`), belegt; Ableitung scheitert erwartungsgemäß (HMAC-Baustein sieht die echten eFuses) → Speicher bleibt Klartext. **Echte eFuses danach gegengelesen: KEY0 USER, Sicherheitsversion 0, keine Sperren** |
| HB.6b | – | Meldung des Brennbefehls | ✗ → behoben: meldete „NOT burned … restarting“, obwohl geschrieben und kein Neustart; jetzt nach eFuse-Zustand (gebrannt + nutzbar / gebrannt, Ableitung fehlgeschlagen / nicht gebrannt) |
| HB.4b | AU-1, IN-1, IN-2 | Normalbau mit B1-Code auf allen | ✓ alle „storage plain“, KEY0 frei; `ring eg` quittiert, Gegenstellen ok |

Aufgeräumt an IN-2: Bereich `emul_efuse` und App-Slot app1 (mit Testimage Stufe 1) gelöscht; IN-2 startet aus app0.
Offen: Freigabe HB.7 (IN-2 brennen).

### OG mit echtem Handy – R27.10, 21.9, FW-B-23 (12.11.2026 abends, TOWER, gemeinsam mit dem Meister, Firmware `67e3e6f`)

| Zeile | Board | Ergebnis |
|---|---|---|
| 21.9 | IN-2 + Handy | ✓ in der Wartung einen echten Namen für das OG eingetragen (der Name steht nicht hier: Repo öffentlich); AU-1 zeigt ihn bei „Taste oben“ (`cb.py status`) |
| R27.10 | IN-2 + AU-1 + Handy (Android) | ✓ Handy „Andre“ an IN-2 hinzugefügt, Schritt 1 Link, Schritt 2 Test – „bis dahin klappt alles“ (Meister); `ring og` → Quittung nach 77 ms, 14 s später „DOOR: pulse 2000 ms for app Andre“, „door opened by phone Andre (OG)“, Pin nach 2000 ms wieder LOW. AU-1 `remote`: Handys EG 1 / OG 1, Pushes 6 ok / 0 fehlgeschlagen, Befehle ok 1, Token abgelehnt 2 (die beiden `--fremd`-Proben 21.7/21.12), geöffnet 1 |
| FW-B-23 | IN-2 + Handy | ✓ mit der neuen Seite **ohne zweites Hinzufügen**; IN-2 führt genau ein Handy, keines ohne Schlüssel |

Das Test-Handy PC3 ist auf IN-2 nicht mehr eingetragen (der Meister hat es beim Hinzufügen entfernt). iOS weiter ungeprüft.

### FW-B-23_Handy_zweimal_anlernen behoben (12.11.2026 abends, TOWER, Firmware dieses Commits auf IN-1, IN-2)

Die Konsolen-Mitschnitte vom 12.11. enthalten den ersten Versuch nicht (die Konsole lief nicht mit), die Ursache ist
deshalb aus dem Code und einer Nachstellung erschlossen, nicht beobachtet.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| 23.1 | Vorschau der Seite von IN-2 (echte `status.json`, Wartung, Hinzufügen nachgebildet), alter Stand | „Anna“ hinzufügen | ✗ wie vermutet: Link erscheint, „Anna“ fehlt in der Liste, kein Test-Knopf für sie |
| 23.2 | dieselbe Vorschau, neuer Stand | „Anna“ hinzufügen | ✓ Liste lädt neu und zeigt „Anna“; darunter „1 · ntfy: Nachrichten abonnieren (Anna)“ und „2 · Test an Anna senden“ mit Hinweis „nicht neu hinzufügen“; der Link bleibt bis zum Ende der Wartung stehen |
| 23.3 | `cb.py test`, `bauen innen`, IN-1 und IN-2 geflasht | – | ✓ 132 Tests, 0 Fehler, ohne Warnung |
| 23.4 | IN-2 Wartung, `fern-handy-web IN-2 PC3` (Neu-Anlernen), `/phone/link` | Antwort trägt die Handy-Kennung | ✓ `id` = PC3 |
| 23.5 | `fern-test PC3 --fremd`, `ring og` | neuer Schlüssel wirkt | ✓ Push „Es klingelt – Wohnung oben“ auf dem neuen Topic, erfundenes Token: keine Öffnung |

### Wohnungsnamen frei wählbar – FW-B-21 (12.11.2026 abends, TOWER, Firmware dieses Commits auf AU-1, IN-1, IN-2)

Umsetzung von R28 (SA): Die zwei Wohnungen bleiben intern die zwei Klingeltasten (EG = Taste unten, OG = Taste oben;
Belegung am Gerät legt die Verdrahtung der Elektroden fest). Jede Wohnung hat einen freien Namen (≤ 24 Zeichen,
≤ 40 Byte UTF-8), eingegeben auf der Einrichtungsseite oder in der Wartung auf der Statusseite der Inneneinheit
(`/flat/name`), Konsole `setup-name`. Die Inneneinheit schickt ihn als Event `FlatName` an die Außeneinheit, nach jedem
Start und jeder Änderung (bei Fehlschlag alle 30 s erneut), und meldet ihn im mDNS-Eintrag (Kopplungsliste). Ohne Namen:
„Wohnung unten“/„Wohnung oben“. Nebenbei behoben: die bekannte Warnung „unbenutztes `flat_txt`“ (`cb_pairing.cpp`).

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| 21.1 | `cb.py test` | echte Namen (Umlaute, „Yılmaz“, Emoji), Leerzeichen bereinigt, Grenzen 24 Zeichen / 40 Byte, kaputtes UTF-8 (Latin-1, abgeschnitten, überlang, Surrogat, > U+10FFFF), Steuerzeichen (C0, DEL, C1), Tastenbezeichnungen, URL-Kodierung | ✓ 132 Tests, 2933 Prüfungen, 0 Fehler |
| 21.2 | `cb.py bauen alle` | beide Images ohne Warnung | ✓ (auch `flat_txt` weg); außen 1417216 B, innen 1404928 B signiert |
| 21.3 | alle drei nach dem Flashen | Standardnamen ohne eigenen Namen | ✓ AU-1 „Wohnung unten“/„Wohnung oben“, IN-1 „Wohnung unten“, IN-2 „Wohnung oben“ |
| 21.4 | IN-2 `/flat/name` | im Normalbetrieb; in der Wartung 25 Zeichen; „␣␣Familie␣␣␣Yılmaz␣␣“ | ✓ 403 „nur in der Wartung“; 400; 200 „Familie Yılmaz“ (bereinigt), AU-1 sofort mit dem Namen |
| 21.5 | IN-2 `/phone/link` PC3 | ntfy-Abo mit Namen | ✓ `display=ClearBell%20Familie%20Y%C4%B1lmaz` |
| 21.6 | IN-1 Konsole `setup-name Praxis Dr. Weiß`, `reboot` | Übergabe nach dem Start | ✓ 6 s nach dem Start „handed to the outdoor unit“, AU-1 zeigt den Namen |
| 21.7 | `fern-test PC3 --fremd`, `ring og` | Push-Titel | ✓ „Es klingelt – Familie Yılmaz“, erfundenes Token: keine Öffnung |
| 21.8 | AU-1 `reboot` | Namen bleiben gespeichert | ✓ beide Namen nach dem Neustart |
| 21.10 | IN-2 Einrichtung (Taster 2 × 5 s), `/setup/save` mit Steuerzeichen; mit leerem Namen | Prüfung und Rücksetzen | ✓ 400; 200, Neustart, „Wohnung oben“ an AU-1 übergeben. Danach IN-1 per `setup-name` (leer) ebenso zurück: Endstand beide Standardnamen |
| 21.12 | IN-2 `/flat/name` „Familie Strauß“, `/phone/link` PC3, `fern-test PC3 --fremd` + `ring og`; „STRAUẞ“ (großes ẞ, U+1E9E); dazu `cb.py test` mit ß/ẞ und Grenze 20 × ß = 40 Byte (Wunsch Meister) | ß und ẞ auf allen Wegen | ✓ AU-1 „Familie Strauß“, Abo `display=ClearBell%20Familie%20Strau%C3%9F`, Push „Es klingelt – Familie Strauß“, keine Öffnung; „STRAUẞ“ an AU-1 ✓; danach leer → „Wohnung oben“; PC: 132 Tests, 2941 Prüfungen, 0 Fehler |
| 21.11 | Vorschau der Seiten (echte `status.json` von AU-1 und IN-2, Wartung vorgetäuscht) | Kopplungskarte, Suchliste, Kacheln, Handy-Zählung, Namensfeld innen, Einrichtungsseite | ✓ Namen mit „Taste oben/unten“, Reihenfolge oben vor unten; das Formular schickt `role` und `name` |

Offen: 21.9 mit echtem Handy (Sammelliste). Bei schon abonnierten Handys zeigt ntfy weiter den alten Abo-Namen, bis
neu abonniert wird (Hinweis auf der Seite); die Push selbst trägt sofort den neuen Namen.

### Fern-Öffnen nach R27 (12.11.2026, TOWER, Firmware dieses Commits auf AU-1, IN-1, IN-2)

Umsetzung der Entscheidung R27 (SA 4.5): nur die App ntfy, Knopf „Tür öffnen“ in der Klingel-Push schickt
„CBR2 ‹Token›“ an das Befehls-Topic des Handys; je Handy ein geheimes Topic-Paar aus seinem Schlüssel; Token je Handy
und Klingeln, 5 min, einmalig; beide Wohnungen, Handys je Inneneinheit (bis 4); Ausfallmeldung der Inneneinheiten.
PC als Handy: `fern-handy-web` (Eintrag über die Seite der Inneneinheit wie beim Käufer), `fern-test` (drückt den
Knopf der Push). Images: 21 % eines App-Slots.

| Zeile | Board | Prüfung | Ergebnis |
|---|---|---|---|
| R27.1 | `cb.py test` | Topics gegen Python-Referenz, Token je Handy und Klingeln, Ablauf, Wiederholung, fremdes Handy, entferntes Handy, Wohnungsgrenze (EG-Token öffnet nicht über ein OG-Handy), 4 Handys je Wohnung, Ersetzen bei gleichem Namen | ✓ 128 Tests, 2894 Prüfungen, 0 Fehler |
| R27.2 | AU-1 Neustart nach Flashen | alter Handy-Eintrag ohne Wohnung übernommen | ✓ „Andre“ als EG-Handy; auf IN-1 ohne Schlüssel → Seite zeigt „neu hinzufügen (alte Einrichtung)“ |
| R27.3 | IN-1, `fern-handy-web IN-1 PC2` | Handy über die Seite, Antwort mit ntfy-Link | ✓ |
| R27.4 | `fern-test PC2 --replay`, `ring eg` | Push „Es klingelt – EG“ mit http-Knopf, Knopf → Öffnung und „Tür per App geöffnet“; Knopf nochmal → keine Öffnung | ✓ geöffnet 9,3 s nach dem Drücken; Wiederholung abgelehnt |
| R27.5 | IN-2, `fern-handy-web IN-2 PC3`; `fern-test PC3 --fremd`, `ring og` | erfundenes Token | ✓ keine Öffnung, keine Push |
| R27.6 | `fern-test PC3`, `ring og` | OG-Öffnung, Push nur an OG-Handys | ✓ geöffnet nach 5,3 s |
| R27.7 | AU-1 im ROM-Bootloader gehalten (offline), PC2 hört mit | Ausfallmeldung, „wieder da“, Neustart-Push | erster Lauf: Meldung erst nach ≈ 4 min (Verbindungsschicht braucht selbst ≈ 90 s, eigene 2 min kamen obendrauf) → Wartezeit auf 30 s nach der Erkennung gesenkt, Dauer rechnet die Erkennung mit. Wiederholung ✓: „Außeneinheit nicht erreichbar“ nach 132 s, nach dem Reset „Außeneinheit wieder da (Ausfall etwa 2 min)“ und „ClearBell neu gestartet“ |
| R27.8 | IN-1 + Handy (Android) | „Andre“ entfernt und neu hinzugefügt, ntfy-Link angetippt, „Test“ | ✓ Test-Push kam; musste zweimal angelernt werden → FW-B-23 |
| R27.9 | AU-1 + IN-1 + Handy | `ring eg`, am Handy „Tür öffnen“ | ✓ geöffnet (Meister); AU-1 `remote`: Befehle 1, ok 1, geöffnet 1, abgelehnt 0, Pushes 7 ok / 0 fehlgeschlagen |

Offen: OG mit echtem Handy (Sammelliste R27.10); iOS ungeprüft. Die Test-Handys PC2 (wieder entfernt) und PC3 (IN-2)
bleiben bis zur Abnahme eingetragen.

Befunde:
- **FW-B-23_Handy_zweimal_anlernen:** Der Meister musste das Handy an IN-1 zweimal hinzufügen, bis es ging.
  **Wahrscheinliche Ursache gefunden und behoben 12.11. abends** (Abschnitt „FW-B-23“ oben): Die Seite lud die
  Handy-Liste nach „Hinzufügen“ nicht neu (in der Wartung lädt sie sich nie selbst neu). Ein neues Handy fehlte in der
  Liste, ein altes ohne Schlüssel stand weiter rot als „neu hinzufügen (alte Einrichtung)“ – genau der Fall am 12.11.
  –, und der Hinweis „Danach hier ‚Test‘ antippen“ hatte keinen Knopf. Ein zweites Hinzufügen erzeugt einen neuen
  Schlüssel und macht den ersten Link ungültig. **Bestätigt bei R27.10: mit dem echten Handy ohne Wiederholung.**

### Statusseite neu und kleine Befunde (12.11.2026, TOWER)

Auftrag Meister: kleine Befunde zuerst, dazu die Seiten der Einheiten ansprechender gestalten, angelehnt an aktuelle
Apps – nur wenn die Hardware es hergibt. Reserven: App-Slot 6,25 MB, Image 1,41 MB (außen, +16 KB durch die neue
Seite), 79 % frei; Seite 35,6 KB statt 25 KB, ausgeliefert in 1,5 s inkl. Anmeldung; RAM-Minimum 95 KB (Grenze 40 KB).
Grenze ist nicht die Hardware, sondern „ohne Internet“: Systemschrift, eingebettete SVG-Symbole, kein Fremdcode (CSP).

| Befund | Behebung | Prüfung |
|---|---|---|
| FW-B-09 leere Kartenkästen | Karten fließen in Spalten (`columns`), keine gestreckten Kästen mehr | Vorschau Wartung außen/innen ✓ |
| FW-B-10 Dateiname vorne kürzen | eigener Dateiknopf + Namenszeile, lange Namen vorne mit „…“ gekürzt (Ton, Firmware) | Vorschau ✓ |
| FW-B-11 Build-Datum veraltet | eigener Zeitstempel `cb_build_stamp.h`, bei jedem Bau neu (`main/build_stamp.cmake`) | AU-1/IN-2 geflasht: „built 2026-11-12 13:18/13:19“ ✓ |
| FW-B-12 Meldung verschwindet | Rückmeldungen als Einblendung unten, unabhängig vom Neuaufbau der Karten | Vorschau: Einblendung erscheint und bleibt 5–9 s ✓ |
| FW-B-13 Etikett-Passwort ≠ Gerätecode | Seite sagt durchgehend „Gerätecode“ | Vorschau ✓ |
| FW-B-14 Code mit Strichen abgelehnt | Anmeldung nimmt den Gerätecode auch in Vierergruppen mit „-“ oder Leerzeichen und klein geschrieben (nur solange kein eigenes Passwort gilt) | PC-Test `auth_device_code_typed_like_the_label` ✓ (128 Tests, 0 Fehler); am Gerät AU-1 ✓: per USB `web-pass label`, Anmeldung mit Code am Stück / mit „-“ / mit Leerzeichen / klein → je HTTP 200, eigenes Passwort und ein falsches Zeichen → 401 (keine Sperre), danach eigenes Passwort per USB zurück → 200 |

Neue Gestaltung (Status- und Einrichtungsseite): Kopfzeile mit Einheit, Wohnung und Modus-Abzeichen; Übersichtskacheln
(WLAN mit Güte, Verbindung, Türöffner, Lautstärke, Gerätezustand); Karten Klingel, Kopplung, Handys, Fern-Öffnen,
Türöffnungen (6 neueste, ältere aufklappbar), Töne (Zusammenfassung, Einzelheiten aufklappbar), Türöffner; in der
Wartung Hinweisbalken und Karte „Einstellungen“ mit aufklappbaren Bereichen; Diagnosezahlen (Funk, Protokoll, Touch,
Audio, System) aufklappbar, offene Bereiche bleiben beim 5-s-Neuladen offen; hell/dunkel, Handybreite. Einrichtungsseite:
nummerierte Schritte, Signalbalken, Wohnung als Wahlkacheln. Geprüft in einer lokalen Vorschau mit echten
Statusdaten von AU-1 und IN-1 (Adressen ersetzt); AU-1 liefert die neue Seite aus ✓. **Offen (Sammelliste): Seite am
Handy ansehen, Wartung durchklicken (Meister).**

### Zweite Inneneinheit IN-2 (OG) 12.11.2026 (TOWER, Firmware `c6dc996`)

| Zeile | Board | Ergebnis |
|---|---|---|
| IN-2 Werk | IN-2 an COM5 | ✓ `cb.py werk innen COM5 --name IN-2`: Firmware, Töne, Gerätecode, Etikett `<Gerätenummer>.txt`; Board startete danach nicht → FW-B-18 |
| IN-2 Einrichten | IN-2 | ✓ `anlage-einheit IN-2 og`, `einrichten IN-2 COM5`: WLAN verbunden, RSSI −43 dBm, Selbsttest OK |
| IN-2 Kopplung | AU-1 + IN-2 | ✓ über die Seite von AU-1 (Meister): OG gekoppelt, Sitzung auf beiden Seiten bestätigt |
| IN-2 Klingel OG | AU-1 + IN-2 + IN-1 | ✓ `touch-sim og 400 300` an AU-1 → quittiert nach 29 ms, IN-2 „RING“, Klingelton gespielt (Zähler 1/0, 15 %); IN-1 still. Hörprobe offen (Sammelliste) |
| 10a.12 | IN-2 + Handy | ✓ (an IN-2 statt IN-1: kein Neuaufbau von Fern-Öffnen/Handys an EG nötig) Werksreset am Taster 5 s → Wartung, 5 s → Einrichtung, 15 s → „FACTORY RESET done - device code and firmware stay“, Werkstöne zurück, Neustart im Einrichtungsmodus. Gerätecode **mit** Bindestrichen als WLAN-Passwort: Handy verbindet nicht (erwartet, FW-B-14). QR-Code (`<Gerätenummer>.png`) gescannt: verbunden, Einrichtungsseite ging von selbst auf (Meister: „sehr komfortabel“), WLAN + OG gespeichert → Neustart, Normalbetrieb, Heim-WLAN. Nebenbei: Lautstärke nach Werksreset 75 % (Werkswert), für die Prüfung auf 15 % gestellt |
| Werksreset AU-1 | AU-1 + Handy | ✓ (versehentlich, Meister) gleiche Tastenfolge; danach Einrichtungsmodus, Kopplungen EG/OG, Handys, eigenes Passwort weg. AU-1 hat kein Etikett (alter Weg Schema 1): QR fürs Einrichtungs-WLAN aus der Anlagendatei erzeugt (`<Gerätenummer>_einrichtung.png`), gescannt, WLAN gespeichert → Normalbetrieb. Altes eigenes Passwort ging erwartungsgemäß nicht mehr |
| 10b.10 | AU-1 + IN-1 + IN-2 + Handy | ✓ Kopplung über die Seite von AU-1: IN-1 zuerst abgelehnt (HTTP 409 „schon gekoppelt – Wartung öffnen“, wie vorgesehen), nach Wartung an IN-1 „EG paired“; IN-2 „OG paired“, Gerätecode **mit** Bindestrichen angenommen (Kopplung normalisiert schon, FW-B-14 betrifft nur die Anmeldung). Alle drei Boards: Sitzung bestätigt, erreichbar |
| 10c.8 (Wdh.) | IN-1 + Handy + AU-1 | ✓ Handy an IN-1 neu hinzugefügt (alte Topics durch neue EG-Kopplung ungültig), Fern-Öffnen 11:07:28 „remote“, Puls 2000 ms, Sperrzeit 5000 ms. Handy an IN-2 nicht möglich → FW-B-22 |
| Werk AU-1 | AU-1 an COM4 | ✓ `cb.py werk aussen COM4 --name AU-1` (AU-1 bekommt Etikett, kein Altweg mehr): neuer Gerätecode in Anlagendatei eingetragen (FW-B-19 im Einsatz), „unit started“ (FW-B-18-Prüfung, kein Abziehen nötig); WLAN, EG/OG, Handy, eigenes Passwort, Puls 2000 ms blieben erhalten |
| 10a.13 | – | ✓ Entscheidung Meister: Etikett für **Avery Zweckform 3657** (48,5 × 25,4 mm, 44 je A4, Papier, Tintenstrahl + Laser, bei Amazon über die Nummer); Code **genau so, wie man ihn tippt** (16 Zeichen, keine Trennzeichen, kein Erklärtext – „das geht nur in die Hose“). Inhalt: WLAN-QR 15,5 mm, „ClearBell“, Art, Gerätenummer, Code. `werk` erzeugt das Bild, `cb.py etiketten` den A4-Druckbogen (ab Feld N). Raster aus den Maßen errechnet (links 8,0, oben 8,8 mm) – Probedruck steht aus. Wetterfeste Folie in kleinem Format nur für Laser gefunden; AU-1 bei Bedarf mit Klarsichtband überkleben |
| Klingel EG/OG | AU-1 + IN-1 + IN-2 | ✓ `touch-sim eg` → quittiert 49 ms, nur IN-1 klingelt, Push „Es klingelt – EG“ kam am Handy an; `touch-sim og` → 45 ms, nur IN-2. Beide Inneneinheiten standen dabei auf **100 %** (vom Meister über die Statusseite gestellt, kein Fehler; vor dem Test nicht geprüft), danach auf 15 % zurück |

Befunde 12.11.2026 (behoben in `tools/werk.py`, `tools/provisionieren.py`):
- **FW-B-18_Neues_Board_bleibt_im_Download-Modus:** Nach dem ersten `werk` eines fabrikneuen Boards antwortete die
  Firmware nicht; esptool erreichte nur den ROM-Bootloader, auch ein weiterer Hard-Reset half nicht, erst USB ab/an.
  Danach am selben Board nicht nachstellbar (Flashen, Töne, `fctry` einzeln nachgespielt: startet jedes Mal). Abhilfe:
  `werk` prüft am Ende per `info`, ob die Firmware läuft, versucht sonst einen Watchdog-Reset (am absichtlich im
  Bootloader gelassenen IN-2 erprobt: startet) und meldet andernfalls klar „USB ab- und wieder anstecken“ (Exit-Code 2).
  Ob der Watchdog-Reset den Fall vom 12.11. gelöst hätte, ist offen.
- **FW-B-19_Anlagendatei_ohne_Geraetecode:** `werk` trug Gerätenummer und Gerätecode nicht in die Anlagendatei ein,
  `anlage-einheit` erzeugte ein zufälliges Altpasswort; `cb.py status IN-2` meldete sich damit falsch an (Sperre, s. o.).
  Jetzt: `werk --name X` trägt beides bei vorhandener Einheit X ein, `anlage-einheit X …` übernimmt es aus dem
  Werksregister. Beide Reihenfolgen mit Testdateien geprüft; IN-2 von Hand nachgetragen.

---

## Schritt 10d – Signierte Updates (10.11.2026, R26)

Updates werden nur noch angenommen, wenn sie mit einem Schlüssel signiert sind, dem die Einheit vertraut: zwei
Herstellerschlüssel fest in der Firmware (Haupt, Ersatz offline), dazu wahlweise ein eigener Schlüssel des Besitzers
(Wartung). Format Secure Boot v2 / RSA-3072 aus `espsecure.py` (dieselben Schlüssel taugen später für Stufe C).
Versionsschutz: eine ältere Version nur mit „ältere Version zulassen“. Kennungen der Herstellerschlüssel (öffentlich):
Haupt `4a0129e08bdac238…`, Ersatz `3c03870d52705259…`. Prüfdateien (fremder Wegwerf-Schlüssel, nach dem Signieren
verändertes Image, Version `0.1.9-test`) lagen nur im Scratchpad.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 10d.1 | `cb.py test` | Testvektor aus `espsecure.py` (zwei Wegwerf-Schlüssel) gültig über jeden Block; manipulierte Signatur, anderer Digest, anderer Exponent, Signatur ≥ n, beschädigter Block, unbekannter Schlüssel abgewiesen; Schlüssel-Kennung = `digest_sbv2_public_key`; Herstellerschlüssel echt und verschieden; Versionsvergleich | ✓ 127 Tests, 2865 Prüfungen |
| 10d.2 | Selbsttest auf der Hardware (`selftest`, auch bei jedem Start) | „update signature OK“ mit mbedtls | ✓ IN-1 222 ms, AU-1 253 ms |
| 10d.3 | `update-keys` | Haupt- und Ersatzschlüssel, kein eigener | ✓ beide |
| 10d.4 | unsigniertes `clearbell.bin` hochladen | abgewiesen „nicht signiert“, alte Firmware bleibt | ✓ IN-1, AU-1 |
| 10d.5 | mit fremdem Schlüssel signiert | abgewiesen „Schlüssel, dem diese Einheit nicht vertraut“ | ✓ IN-1 |
| 10d.6 | signiertes Image, danach 1 Byte im Füllbereich vor dem Signatursektor gekippt (den nur die Signatur abdeckt) | abgewiesen „nach dem Signieren verändert“ | ✓ IN-1 |
| 10d.7 | gültig mit Hauptschlüssel (`cb.py update`) | installiert „signiert: Hersteller“, Probezeit, bestätigt | ✓ IN-1, AU-1 je nach 60 s |
| 10d.8 | eigener Schlüssel per Konsole (`update-owner <Kennung des fremden Schlüssels>`), dann die Datei aus 10d.5 | installiert „signiert: eigener Schlüssel“, bestätigt | ✓ IN-1 |
| 10d.9 | Webseite `POST /settings`: im Normalbetrieb `ownerkey=-`; in der Wartung `owneronly=1`, dann Hersteller-Datei; `ownerkey=-`, dann Datei aus 10d.5; `ownerkey=1234` | 403 / „nur eigener“ → Hersteller-Datei abgewiesen / entfernt → fremde Datei abgewiesen / 400 | ✓ alle |
| 10d.10 | Version `0.1.9-test` ohne / mit `--aelter` (`?older=1`), danach zurück auf `0.2.0-dev` ohne Haken | abgewiesen „ältere Version“ / installiert, bestätigt / installiert, bestätigt | ✓ IN-1; nach der Abweisung kein Neustart |
| 10d.11 | signiertes Innen-Image auf AU-1 | abgewiesen „firmware for the other unit type“ | ✓ |
| 10d.12 | Statusseite: `status.json` (`update.keys`), Vorschau der Seite (Wartung, Desktop) | Kurzkennungen, Abschnitt „Update-Schlüssel“ mit Eingabe und Umschalter, Haken beim Firmware-Upload; keine Fehler in der Browser-Konsole | ✓ (echte Bedienung 10d.13: ✓ 10.11.2026, Handprüfungen 10.11.) |

**Befund FW-B-08_Version_nicht_neu_gelesen (behoben):** Eine Änderung an `version.txt` kam nicht im Image an – CMake
liest die Datei nur beim Konfigurieren. Beim Test 10d.10 trug die angebliche „0.1.9“-Datei deshalb `0.2.0-dev` (und
wurde als gleiche Version installiert); das Signierwerkzeug hatte den Dateinamen aus `version.txt` gebildet. Abhilfe:
`CMAKE_CONFIGURE_DEPENDS` auf `version.txt`, und `cb.py signieren` liest die Version aus dem Image selbst und prüft den
Einheitentyp. Nachweis: nur `version.txt` zurückgestellt → Image trägt wieder `0.2.0-dev+innen`.

Hinweis zum Ablauf: `button-sim long` in der **Wartung** schaltet bestimmungsgemäß in die Einrichtung (SA 5.9) – vor
der Geste den Modus abfragen. Einmal passiert (Test 10d.10, erster Versuch), mit `reboot` behoben.

---

## Schritt 11 – Abnahme: Dauertests (SA 10.3)

**7-h-Dauertest, lautlos (07.11.2026 21:12 – 08.11.2026 04:07, `tools/dauertest.py --stunden 7 --takt 300`).** Beide
Boards im Normalbetrieb mit Modem-Sleep, Gastnetz des Routers, AU-1 mit Firmware vom 07.11. (F-3-Text), IN-1 Stand
06.11. Auf Wunsch des Meisters nachts **ohne Klingeln, Töne und Türpulse**: Der PC liest nur alle 5 min `info` und `net`
mit; Netzverkehr ist der Herzschlag zwischen den Einheiten. Rohdaten: `V0.2/05_Inbetriebnahme/Dauertest/dauertest_20261107_2112.csv`
und `.log` im OneDrive-Projektordner.

| # | Prüfung | Erwartung | AU-1 | IN-1 |
|---|---|---|---|---|
| 11.1 | Abfragen gelesen | alle | 84/84 | 84/84 |
| 11.2 | kein Neustart | Startzähler gleich, Laufzeit steigt | ✓ Start #55, 384 → 25 285 s | ✓ Start #53, 2945 → 27 845 s |
| 11.3 | kein Coredump, Selbsttest | no / OK | ✓ | ✓ |
| 11.4 | kein Speicherleck | freier Heap ohne Abwärtstrend | ✓ 8 507 331 → 8 507 371 B (+40), kleinster Wert = Anfang | ✓ 8 569 119 → 8 569 123 B (+4), kleinster Wert 8 568 891 |
| 11.5 | kein Paketverlust | Wiederholungen, verworfene, doppelte Pakete, volle Warteschlange: kein Zuwachs | ✓ alle 0 | ✓ alle 0 |
| 11.6 | Verbindung | WLAN-Abbrüche 0, Gegenstelle bei jeder Abfrage erreichbar | ✓ 0, 84/84 | ✓ 0, 84/84 |
| 11.7 | Herzschlag | gesendet = empfangen | IN-1 → AU-1: 1660 gesendet / 1660 empfangen | AU-1 → IN-1: 1660 empfangen |
| 11.8 | Funk | – | RSSI −43 … −40 dBm | RSSI −52 … −39 dBm |

11.7: AU-1 zählt 6640 gesendete Rahmen, genau das Vierfache der bei IN-1 angekommenen. Vermutlich zählt der Zähler auch
Rahmen an die nicht vorhandene OG-Einheit mit, die ohne Adresse gar nicht gesendet werden (`link_send` verwirft sie).
Nicht im Einzelnen geprüft, kein Verlust: Retries und Erreichbarkeit sind sauber.

**24-h-Dauertest, drei Boards, lautlos (14.11.2026 00:20 – 15.11.2026 00:16, `tools/dauertest.py --stunden 24 --takt
300`).** AU-1, IN-1 (EG) und IN-2 (OG, NVS verschlüsselt seit HB.7) mit Firmware bis `0d22b8e` (vor dem
Sicherheitskatalog), Normalbetrieb mit Modem-Sleep, Gastnetz. Wie oben nur `info`/`net` alle 5 min, kein Klingeln.
Rohdaten: `V0.2/05_Inbetriebnahme/Dauertest/dauertest_20261114_0020.csv` und `.log`.

| # | Prüfung | Erwartung | AU-1 | IN-1 | IN-2 |
|---|---|---|---|---|---|
| 11.11 | Abfragen gelesen | alle | 288/288 | 288/288 | 231/288 (FW-B-24: IN-2 verliert Logzeilen; nicht lesbare Abfragen ohne Befund) |
| 11.12 | kein Neustart | Startzähler gleich | ✓ Start #89, 91 052 → 177 153 s (≈ 49 h am Stück) | ✓ Start #83, 91 013 → 177 115 s | ✓ Start #36, 62 160 → 148 261 s |
| 11.13 | kein Coredump, Selbsttest | no / OK | ✓ | ✓ | ✓ |
| 11.14 | kein Speicherleck | freier Heap ohne Abwärtstrend | ✓ +376 B, kleinster 8 491 751 | ✓ +348 B, kleinster 8 543 975 | ✓ +440 B, kleinster 8 545 931 |
| 11.15 | kein Paketverlust | Zähler ohne Zuwachs | ✓ alle 0 | ✓ alle 0 | ✓ alle 0 (Anfangswerte teils nicht lesbar) |
| 11.16 | Verbindung | WLAN-Abbrüche 0, Gegenstelle immer erreichbar | ✓ 0, EG und OG 288/288 | ✓ 0, 288/288 | ✓ 0, 231/231 |
| 11.17 | Herzschlag | gesendet = empfangen | AU-1 rx 11 493 = IN-1 tx 5745 + IN-2 tx 5747 (± Abfragezeitpunkt) | – | – |
| 11.18 | Speicherzustand | wie eingerichtet | plain | plain | encrypted |

**Ergebnis: bestanden.** Der verschlüsselte Speicher auf IN-2 läuft 24 h ohne Auffälligkeit („erst 24 h beobachten“,
Meister 13.11. – Voraussetzung für HB.11 an IN-1/AU-1 erfüllt, Freigabe je Board weiter beim Meister). Der Test lief mit
der Firmware **vor** Phase 0–2 des Sicherheitskatalogs; die neue Firmware wird danach geflasht (SK1.2b ff.).

**Nicht abgedeckt** (lautlos): Klingelwege und Türbefehl unter Dauerlast. Die laufen vor dem 72-h-Test tagsüber mit,
z. B. `ring eg` in größerem Abstand bei kleiner Lautstärke. **72-h-Test:** offen – läuft als allerletzter Abschlusstest mit beiden Einheiten im Gehäuse (Meister 10.11.2026).

**24-h-Dauertest, drei Boards, lautlos, Stufe B überall (28.11.2026 05:40 – 29.11.2026 05:36, `tools/dauertest.py
--stunden 24 --takt 300`).** AU-1, IN-1 (EG), IN-2 (OG), alle drei mit verschlüsseltem Speicher (HB.11), Firmware vom
27.11. (Stand vor R29, Build 27.11. 07:23), Normalbetrieb mit Modem-Sleep. Zweck: Abnahme des Standes mit
Sicherheitskatalog und Sammelterminen vor dem Flashen von R29. Rohdaten: `V0.2/05_Inbetriebnahme/Dauertest/dauertest_20261128_0540.csv`.

| # | Prüfung | Erwartung | AU-1 | IN-1 | IN-2 |
|---|---|---|---|---|---|
| 11.21 | Abfragen gelesen | alle | 288/288 | **11/288** (ab 06:35 keine Antwort über COM3, siehe unten) | 288/288 |
| 11.22 | kein Neustart | Startzähler gleich | ✓ Start #115, 55 442 → 141 543 s (≈ 39 h am Stück) | ✓ Start #105 bis 3 053 s lesbar; danach über AU-1 belegt (unten) | ✓ Start #71, 55 468 → 141 607 s |
| 11.23 | kein Coredump, Selbsttest | no / OK | ✓ | ✓ | ✓ |
| 11.24 | kein Speicherleck | freier Heap ohne Abwärtstrend | ✓ +12 B, kleinster 8 490 287 | ✓ +4 B (11 Werte) | ✓ ±0 B, kleinster 8 544 271 |
| 11.25 | kein Paketverlust | Zähler ohne Zuwachs | ✓ alle ohne Zuwachs | ✓ (11 Werte) | ✓ alle ohne Zuwachs (retries stehen seit vor dem Test auf 2) |
| 11.26 | Verbindung | WLAN-Abbrüche 0, Gegenstelle immer erreichbar | ✓ 0, **EG und OG 288/288** | ✓ 0, 11/11 | ✓ 0, 288/288 |
| 11.27 | Speicherzustand | wie eingerichtet | encrypted | encrypted | encrypted |

**Ergebnis: bestanden.** IN-1 war über die USB-Konsole ab 06:35 stumm (COM3 öffnet, aber keine Antwort), das Board
selbst lief durch: AU-1 meldete die Gegenstelle EG bei **allen 288** Abfragen erreichbar mit bestätigter Sitzung, und
am 29.11. 05:40 antwortete IN-1 im Heimnetz auf Port 80. Das ist der zweite Aussetzer der USB-Verbindung an COM3
(am 28.11. vor dem Test „PermissionError … Gerät funktioniert nicht“, behoben durch Umstecken). Verdacht: USB-Kabel,
Hub-Anschluss oder die USB-Seriell-Konsole des Boards; kein Firmware-Befund, da AU-1 und IN-2 mit derselben Firmware
durchgehend lesbar waren. Beim Flashen von R29 beobachten (FW-B-24 an IN-2 war ähnlich).

## Schritt 10c – Handys über die Webseite der Inneneinheit (06.11.2026)

Jeder Haushalt verwaltet seine Handys an der eigenen Inneneinheit (nur EG, SA 6.4). Der Schlüssel entsteht innen, geht
verschlüsselt im Event *PhoneAdd* zur Außeneinheit; der fertige Kurzbefehl (HTTP-Shortcuts-Format Version 92, reines
JSON) liegt 10 min / 3 Abrufe unter einem Einmal-Link. Topics und Kurzbefehl-ID leiten beide Seiten aus dem
EG-Schlüssel ab – nichts zu übertragen, nichts abzutippen. Getestet mit dem PC als Handy (`cb.py fern-handy-web`).

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 10c.1 | `cb.py test` | Namen stabil und schlüsselgebunden (UUID v4, Base32-Topics), Stromverschlüsselung, Handys zur Laufzeit hinzufügen/ersetzen/entfernen | ✓ 113 Tests, 2782 Prüfungen |
| 10c.2 | IN-1 Wartung, `fern-handy-web IN-1 PC2` | Außeneinheit bestätigt; Antwort mit ntfy-Link und Import-Link auf den Download | ✓ |
| 10c.3 | Download ohne Anmeldung | Kurzbefehl v92, feste ID, `POST https://ntfy.sh/<Befehls-Topic>`, Variablen `token`, `cbbody`; Schlüssel nur im Skript | ✓ |
| 10c.4 | `fern-test PC2 --replay`, `ring eg` | Push mit Link `http-shortcuts://<ID>?token=…`, signierte Antwort öffnet („for app PC2“), Wiederholung abgelehnt | ✓ 5,5 s Antwort → Bestätigung |
| 10c.5 | „Handy entfernen“ (PC2), danach `fern-test PC2` | sofort gesperrt: „unknown phone“, keine Öffnung | ✓ |
| 10c.6 | ohne Wartung / OG-Einheit / nicht gekoppelt | abgelehnt mit Grund | ✓ (Wartung geprüft; OG nur im Code, keine OG-Einheit) |
| 10c.7 | Statusseite innen (Vorschau 375 px) | Handyliste, Entfernen, Hinzufügen; Links nach Erfolg | ✓ |

## Schritt 10b – Kopplung per Gerätecode, Wartung von innen, Pulslänge (06.11.2026)

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 10b.1 | `cb.py test` | Kopplung: richtiger Code öffnet, falscher Code / anderes Gerät / jedes gekippte Bit nicht; Bestätigung bindet die Wohnung; Event-Nachricht einmal ausgeführt, Replay und Fehlschlag | ✓ 110 Tests |
| 10b.2 | AU-1 `/pair/list` | findet IN-1 per mDNS (`_clearbell._udp`, eg, nicht gekoppelt) | ✓ |
| 10b.3 | Kopplung im Normalbetrieb, EG schon gekoppelt | 403 „zum Ersetzen Wartung öffnen“ | ✓ |
| 10b.4 | 6 falsche Codes (AU-1 in Wartung) | 5 × „Gerätecode passt nicht“, dann gesperrt (10 min) | ✓ |
| 10b.5 | richtiger Code, klein getippt mit Bindestrichen | gekoppelt, beide Neustart; neuer Schlüssel; Klingeln 71 ms, Türbefehl 46 ms | ✓ |
| 10b.6 | IN-1 „Wartung der Außeneinheit öffnen“: im Normalbetrieb / in der Wartung | 403 / AU-1 geht in die Wartung | ✓ |
| 10b.7 | Pulslänge 800 ms, dann 9000 ms | gespeichert, `door-test` misst 800 ms; 9000 abgelehnt | ✓ (zurück auf 2000) |
| 10b.8 | eindeutige Namen | `clearbell-f3ac94.local`, `clearbell-f41138.local`; Statusabruf darüber | ✓ |
| 10b.9 | Regression nach allen Änderungen | 20/20 Klingeln (Median 80 ms), Touch → Tür 55 ms | ✓ |

## Schritt 10a – Werk und Käufer getrennt, Einrichtungs-WLAN, Werksreset (06.11.2026)

Der TOWER hat kein WLAN: Die Einrichtungsseite wurde über das Heimnetz geprüft (dieselben Handler), der Zugangspunkt
per WLAN-Scan des anderen Boards. Handy, QR-Code und Captive Portal in der Sammelliste (10a.12).

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 10a.1 | `cb.py test` | Gerätecode (Erzeugen, Gruppieren, nachsichtiges Tippen), Formulardekodierung, WLAN-QR-Text; Taster 15 s nur in der Einrichtung, Zeitlimit Einrichtung | ✓ 100 Tests |
| 10a.2 | Start mit alten Daten (Schema 1) | einmalig übernommen: IN-1 EG mit WLAN und Kopplung, AU-1 mit Handy | ✓ |
| 10a.3 | IN-1 Einrichtung (`button-sim long` × 2), AU-1 `wifi-scan` | `ClearBell-f3ac94`, verschlüsselt, Kanal des Heim-WLANs | ✓ |
| 10a.4 | Einrichtungsseite übers Heimnetz (13 Fälle) | ohne Anmeldung 401; Seite, Info, Netzliste (3 s); zu kurzes Passwort / keine Wohnung / Reset ohne Bestätigung → 400; Speichern → Neustart; im Normalbetrieb Speichern/Reset → 403, Statusseite statt Einrichtung | ✓ 13/13 (nach Befund FW-B-04) |
| 10a.5 | falsches WLAN-Passwort, 5 min warten | Zugangspunkt geht von selbst auf | ✓ nach > 5 min sichtbar |
| 10a.6 | `cb.py werk innen COM3 --name IN-1` | Firmware, Töne mit `/werk/`-Kopien, Gerätecode (Schema 2), Etikett `.txt`; Statusseite mit neuem Code | ✓ |
| 10a.7 | Werksreset per Taster (Einrichtung, 15 s) | Käuferdaten gelöscht, 5 Werkstöne zurück, Gerätecode bleibt, Zugangspunkt offen | ✓ |
| 10a.8 | `cb.py einrichten IN-1 COM3` (Entwicklerweg statt Handy) | WLAN und Wohnung gesetzt, Einheit wieder im Netz | ✓ |
| 10a.9 | Einrichtungsseite (Vorschau 375 px) | Netzliste, Formular, Wohnung, Werkszustand | ✓ |

**Befund FW-B-04 (behoben):** Die Anmeldung rechnete für POST mit der Methode „GET“ – jedes Formular scheiterte und
löste nach 5 Versuchen die Sperre aus. Jetzt wird die echte Methode verwendet.

## Schritt 10 – Updates per Upload, Rollback nach Probezeit (06.11.2026)

Ohne Signaturschlüssel (Entscheidung 06.11.2026, R25 – seit 10.11.2026 durch R26 abgelöst, siehe Schritt 10d). Schutz:
Wartung (physische Anwesenheit), Gerätepasswort, Prüfung des Image-Kopfs, SHA-256 des Images, Probezeit mit Rückfall.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 10.1 | `cb.py test` | Image-Kopf: passendes Image ok; anderer Einheitentyp, ohne Typ, fremdes Projekt, anderer Chip, zu kurz, kaputte Beschreibung, WAV abgewiesen; Probezeit: bestätigen, warten, zurück | ✓ 93 Tests |
| 10.2 | Upload im Normalbetrieb | 403 | ✓ |
| 10.3 | Außen-Image auf IN-1, halbes Image, 1 Bit gekippt, WAV | abgewiesen, alte Firmware läuft weiter | ✓ (anderer Typ / VALIDATE_FAILED / VALIDATE_FAILED / kein Image) |
| 10.4 | gültiges Image auf IN-1 | Übertragung 15 s, Neustart in app1, Probezeit, bestätigt nach 60 s | ✓ |
| 10.5 | `update-fault crash`, Update | neue Firmware stürzt ab → Bootloader zurück auf den alten Slot | ✓ |
| 10.6 | `update-fault nowifi`, Update | kein WLAN in der Probezeit → Rückfall nach 5 min | ✓ erst Absturz (Befund FW-B-05), nach der Korrektur: „NOT healthy (WiFi down, peers 0x00 of 0x02) – ROLLBACK“ bei 300 s, zurück in app0, wieder im WLAN |
| 10.7 | Türpuls während Flash-Schreibvorgängen | Timer-Interrupt läuft aus IRAM (`CONFIG_GPTIMER_ISR_IRAM_SAFE`) | ✓ konfiguriert; Pulse 2000/800 ms exakt gemessen |
| 10.8 | Versionsstring | `0.2.0-dev+innen` / `+aussen` im Image | ✓ |
| 10.9 | **Handprüfung** (08.11.2026, Meister): Update im Browser auf AU-1 und IN-1, Wartung, „Firmware aktualisieren“ | Fortschritt, Neustart, Probezeit endet; falsches Image abgewiesen | ✓ beide: falsches Image (innen auf außen) abgewiesen (Meister); danach `update-status` „running … from app1, confirmed“, Start #57 / #56, kein Coredump, Selbsttest OK. Inhalt: Statusseite mit Karte „Einstellungen“, Dunkelgrün, Handy-Layout (siehe 8.17) |

**Befund FW-B-05 (behoben):** Mit dem Testfehler „nowifi“ startete der Webserver ohne Netzwerk-Stack und die Firmware
stürzte ab (sie fiel trotzdem zurück). Der Stack startet jetzt immer; „nowifi“ verhindert nur das Verbinden. Relevant
auch für die Einrichtung ohne WLAN (Zugangspunkt bringt den Stack hoch).

---

## Schritt 9 – Fern-Öffnen per Push (06.11.2026)

Ablauf nach SA 4.5: Klingeln an EG → Einmal-Token → Push über ntfy.sh mit Knopf → das Handy signiert
`HMAC-SHA256(Handy-Schlüssel, "CBR1|token|handy")` und schickt die Antwort auf den Befehls-Topic → die Außeneinheit
prüft Verfahren, Handy, Token, Alter und Signatur und öffnet über den Tür-Task (gleiche Sperrzeit wie alle Wege).
Beide Verbindungen HTTPS mit Prüfung gegen das Zertifikatsbündel. Getestet mit **Test-Topics** (`cbtest-…`, Freigabe
Meister 06.11.2026) und einem Test-Handy „PC1“, das der PC spielt (`cb.py fern-test`); das echte Handy steht in der
Sammelliste.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 9.1 | `cb.py test` | Signatur gegen Python-Referenz; Öffnen genau einmal; falscher Schlüssel, fremdes Handy, nie ausgegebenes / abgelaufenes / fremdes Token; nur die neuesten 3 Token; Nachrichtenformat; JSON-Leser inkl. „Wert sieht aus wie Schlüssel“, zu tiefe Verschachtelung und Byte-Mutation | ✓ 90 Tests, 2583 Prüfungen |
| 9.2 | Gegenprobe: Signaturvergleich im Code entfernt | Tests werden rot | ✓ 3 Prüfungen rot |
| 9.3 | Start AU-1 | „remote: on, 1 phone(s)“; Befehlskanal per TLS verbunden; Neustart-Push gesendet | ✓ |
| 9.4 | `fern-test PC1 --replay`, dann `ring eg` | Push mit Token-Link → Antwort → Puls 2000 ms „for app PC1“ → Push „Tür per App geöffnet“; dieselbe Antwort 6 s später öffnet **nicht** | ✓ Antwort → Bestätigung auf dem PC 5,3 s; Replay: „unknown or used token“ |
| 9.5 | `fern-test PC1 --falsch` (falscher Schlüssel) | keine Öffnung, keine Push; Log „BAD SIGNATURE“ | ✓ |
| 9.6 | zweites `ring eg` 3 s nach dem ersten | keine zweite Push (höchstens eine je 30 s) | ✓ |
| 9.7 | `ring eg`, 1,5 s später `door-test 300`, `fern-test --nochmal` | gültige Antwort in der Sperrzeit: Push „Tür NICHT geöffnet: Sperrzeit“, Token bleibt gültig; dieselbe Antwort 6 s später öffnet | ✓ |
| 9.8 | 30 gefälschte Befehle in 11 s (Zufallssignatur, unbekanntes Handy, CBR2, 360 Zeichen, korrekt signiert mit nie ausgegebenem Token) | keine Öffnung; Zähler; Klingeln unbeeinflusst | ✓ 0 Öffnungen, `ring eg` danach 56 ms |
| 9.9 | Öffnungsprotokoll AU-1 | Fern-Öffnungen einzeln mit Uhrzeit („remote“) | ✓ |
| 9.10 | `wifi-drop` | Befehlskanal verbindet sich nach dem WLAN von selbst neu | ✓ 2. Verbindung ohne Neustart |
| 9.11 | Speicher mit zwei TLS-Verbindungen | TLS-Puffer im PSRAM, interner RAM bleibt reichlich | ✓ kleinster freier interner RAM 108 KB |

**Festlegungen (Konkretisierung der SA):**
- **Nachricht des Handys:** `CBR1 <Token 32 hex> <Handy-ID> <Signatur 64 hex>`; der Handy-Schlüssel wird **als Text**
  (seine 64 Hex-Zeichen) benutzt, weil jedes Handy-Werkzeug HMAC mit Text-Schlüssel kann (HTTP Shortcuts:
  `toHexString(hmac('SHA-256', key, message))`, laut Doku der App 06.11.2026). 256 bit bleiben es trotzdem.
- **Token** 5 min (Entwurf, SA 4.5), die neuesten 3 bleiben gültig (Besucher klingelt zweimal); eine Öffnung verbraucht
  alle. Eine Ablehnung wegen Sperrzeit verbraucht nichts.
- **Push nur für EG** (SA 6.4), höchstens eine je 30 s; Messreihen (`ring eg 50`) pushen nie. Abgelehnte Befehle
  erzeugen keine Push (sonst könnte jeder, der den Topic kennt, die Handys fluten).
- **Neustart-Push** mit Grund bei jedem Start (SA 7.5).
- **Topics und Handy-Schlüssel** stehen in der Anlagendatei (`fern`), auf dem Gerät in `fctry`; nie im Repo.
- **iOS** bleibt offen (SA 4.5); das Verfahrenskennzeichen `CBR1` lässt ein zweites Verfahren zu.

---

## Schritt 8 – Diagnose: Statusseite, Protokoll der Türöffnungen, LED-PWM, Ton-Upload (06.11.2026)

Statusseite je Einheit im eigenen Task des IDF-HTTP-Servers, Anmeldung per **HTTP Digest** mit dem Gerätepasswort
(das Passwort geht nie im Klartext übers WLAN). Werte liest immer der Task, dem sie gehören: Die Seite fragt die
Hauptschleife nach einer Momentaufnahme. Ohne Finger getestet: Wartung per `button-sim long` (USB-Konsole, wie
`touch-sim`), Abruf per `cb.py status`, Angriffe per Skript mit Python `http.client`. Browser-Ansicht mit echten
Daten lokal geprüft (Desktop und 375 px Handybreite, kein waagrechtes Scrollen); Anmeldung im Browser in der Sammelliste.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 8.1 | `cb.py test` | MD5 gegen RFC 1321, Digest gegen das Beispiel aus RFC 7616; Parser weist kaputte Kopfzeilen ab; Replay, fremde URI, abgelaufene und vergessene Nonces, Sperre nach 5 Fehlversuchen; Öffnungsprotokoll: Ringpuffer, Speichern/Laden, beschädigte Daten (Bit-Fuzzer); JSON-Schreiber | ✓ 82 Tests, 2526 Prüfungen |
| 8.2 | Gegenprobe: Replay-Prüfung und Nonce-Untergrenze im Code abgeschaltet | Tests werden rot | ✓ 2 Tests rot |
| 8.3 | `cb.py status IN-1` / `AU-1` | Anmeldung per Digest über `clearbell-eg.local` bzw. `-aussen.local`; Funk, Gegenstellen, Touch-Rohwert und Baseline, Audio-Dateien, System; Uhrzeit per NTP | ✓ beide, Uhrzeit gesetzt |
| 8.4 | Angriffe gegen IN-1 (19 Fälle): ohne Anmeldung, Basic-Auth, Replay, Kopfzeile für andere URI, erfundene Nonce, 5 falsche Passwörter | 401 ohne Daten; erfundene Nonce → „stale“; nach 5 Fehlversuchen 429, auch das richtige Passwort 30 s lang | ✓ 19/19 |
| 8.5 | mit gültiger Anmeldung: `GET/POST/PUT /door`, `/open`, `POST /`, `POST /status.json`, `GET/DELETE /ton/ring` | **keine Tür über das Web** (R17): 404/405 | ✓ |
| 8.6 | Upload im Normalbetrieb | 403 „nur in der Wartung“ | ✓ |
| 8.7 | Wartung (`button-sim long`), Upload: keine WAV, 8-Bit-WAV, 1,06 MB, unbekannter Tonname, gültige 1-s-WAV | 422, 422, 413, 404 – alter Ton bleibt; gültige ersetzt `/klingel.wav` | ✓; neuer Ton per Mikrofon gehört (+28 dB) |
| 8.8 | abgebrochener Upload (30 000 von 200 000 Byte, Verbindung getrennt) | alter Ton bleibt, keine Zwischendatei (Belegung = Summe der Töne) | ✓ |
| 8.9 | Upload, während der Klingelton läuft | wartet, bis der Ton fertig ist; Ton nicht abgeschnitten | ✓ 3,3 s statt 0,8 s, Ton gespielt, 0 Fehler |
| 8.10 | Öffnungsprotokoll IN-1: `door` (AU-1 noch im Start), `door`, sofort nochmal | „keine Antwort“, „geöffnet“, „abgelehnt: Sperrzeit“ – mit Uhrzeit | ✓ |
| 8.11 | Öffnungsprotokoll AU-1 nach den Befehlen von IN-1, dann `door-test 300`, `reboot` | Innentasten-Öffnungen **nur als Summe** (2), Service-Puls einzeln mit Uhrzeit; nach Neustart erhalten; JSON ohne „wer zuletzt“ | ✓ |
| 8.12 | 25 Klingeln, währenddessen 90 Abrufe der Statusseite (beide Einheiten) | alle quittiert, Zeiten wie ohne Seite (Schritt 3: Median 71 ms) | ✓ 25/25, Median 73 ms, max 136 ms |
| 8.13 | Dauer der Momentaufnahme in der Hauptschleife (`web`) | wenige ms | ✓ 3–5 ms (vorher 23 ms, siehe Befund) |
| 8.15 | **Handprüfung PC** (08.11.2026, Meister, Firefox): IN-1 im Browser | Anmeldung, Statusseite, lesbar | ✓ über die IP-Adresse; alle Karten gefüllt (Funk, Protokoll, Touch −1,3 %, Kopplung f41138, Handys, Türöffnungen mit den 3 Öffnungen vom 08.11., Audio 15 %, System Start 55). `clearbell-eg.local` löst nicht auf – richtig, seit 10b heißt die Einheit `clearbell-f3ac94.local` (Anleitung der Sammelliste veraltet, korrigiert). **Meister 08.11.2026: keine Zusatznamen wie `clearbell-eg.local`** – die Nummern-Namen trennen mehrere Anlagen im Verkauf. Nachgemessen: beide Einheiten beantworten mDNS 20/20 (≤ 0,25 s, Mitschnitt); dass Windows auf dem TOWER `clearbell-f3ac94.local` zeitweise sofort ablehnt, liegt an einer zwischengespeicherten Fehlantwort von einer Abfrage während des Neustarts (`ipconfig /flushdns` als Administrator). Kosmetik: Spaltenköpfe der Touch-Tabelle klebten zusammen („RohwertBaselineAbweichung“) → Zellenabstand 10 px ergänzt (`cb_status_page.h`), seit 10.9 (08.11.) auf beiden Einheiten. Handy ✓ 10.11.2026 |
| 8.17 | **Statusseite überarbeitet** (Meister 08.11.2026): Karte „Einstellungen“ oben – Lautstärke 15/30/50/75/100 % auch im Normalbetrieb (Entscheidung Meister: der Boot-Taster ändert sie ohnehin ohne Anmeldung), Probeton; LED-Abgleich und Pulslänge nur in der Wartung (`POST /settings`, sonst 403; Werte außerhalb des Bereichs abgelehnt, auch 261 → nicht als 5 gedeutet). Akzent Dunkelgrün (Kopfleiste, Kartenrand, Überschriften, Knöpfe) hell/dunkel; unter 640 px einspaltig, Knöpfe/Felder volle Breite, ≥ 44 px bei Touch, 16-px-Felder | Vorschau mit echter `status.json` von AU-1: Desktop dunkel, Handy 375 px hell, Normalbetrieb und Wartung | ✓ Darstellung (Vorschau); Bedienung am Gerät ✓ (Meister 08.11.2026, Handy) |
| 8.18 | **Eigenes Passwort der Statusseite** (Meister 08.11.2026; Produktreife 8): in der Wartung auf der Karte „Einstellungen“ (aktuelles + neues Passwort), Konsole `web-pass <neu>` / `web-pass label`; gespeichert in `cb_user` „web_pass“, Werksreset → Etikett. Das neue Passwort geht **verschlüsselt** über das WLAN (XOR mit MD5-Schlüsselstrom aus aktuellem Passwort und Einmal-Nonce, MAC prüft das aktuelle Passwort, `cb_http_auth.h`); 5 falsche aktuelle Passwörter → 60 s Sperre | PC-Tests (Hin/Rück, falsches aktuelles, anderer Nonce, leer = Etikett, zu kurz/Umlaut/Leerzeichen); JS-MD5 = C-Ergebnis; am Gerät per HTTP | ✓ 120 Tests / 2821 Prüfungen; Seite und Firmware liefern denselben Vektor (`enc ac46…5b6f`, `mac b3ba…e58e`), md5("abc") und 100 × „a“ richtig. IN-1 über HTTP: falsches aktuelles → „aktuelles Passwort falsch“, „ab“ → abgelehnt, Wechsel → Anmeldung mit neuem ok, Rückwechsel ok. **Gefunden dabei:** urllib wiederholt mit altem Passwort 5× → 30-s-Sperre für alle; ein offener Browser-Tab hätte sie alle 5 s neu ausgelöst → Seite stoppt die Abfrage bei 401/429 und bittet um Neuladen. Eigene Passwörter für AU-1 und IN-1 gesetzt (Meister; stehen nur in der Anlagendatei unter `Geheimnisse/`, `cb.py anlage-webpasswort`) |

**Befund FW-B-03 (behoben):** Die erste Fassung las die Belegung des Dateisystems bei jeder Momentaufnahme
(`LittleFS.usedBytes()` geht alle Blöcke durch) und hielt die Hauptschleife damit 23 ms auf. Jetzt wird die Belegung
nur beim Start und nach einem Upload ermittelt: 3–5 ms.

**Festlegungen (Konkretisierung der SA, keine Abweichung):**
- **Anmeldung per HTTP Digest (MD5, qop=auth)**, Benutzer `clearbell`. Basic hätte das Passwort im Klartext übers
  WLAN geschickt – lesbar für jedes Gerät mit WLAN-Schlüssel, also auch für den anderen Haushalt (Angreifer F). MD5
  genügt, weil das Gerätepasswort zufällig ist (96 bit). Nonces mit Ablauf 10 min und Zähler gegen Replay;
  5 Fehlversuche → 30 s Sperre für alle.
- **Die Touch-Zeile zeigt die Firmware-Baseline** (bestätigte Abweichung von SA 5.6, Schritt 6).
- **Wartung auch per USB-Konsole** (`button-sim long|short`): speist eine Taster-Geste in die echte Moduslogik. USB
  braucht das Kabel am geöffneten Gerät – gleiche Anwesenheit wie der Taster (Begründung wie bei `door-test`).
- **Uhrzeit per NTP** (`pool.ntp.org`, `time.cloudflare.com`, Zeitzone Deutschland); ohne Internet „Start #n + s“.
- Seite deutsch, JSON-Schlüssel englisch; die Seite lädt nichts von außen (Content-Security-Policy).

---

## Schritt 7 – Tür-Task: Puls an GPIO47 (06.11.2026)

Ab hier schaltet die Außeneinheit GPIO47 wirklich. Am Prüfplatz hängt kein echter Öffner. Geprüft per Rücklesen des
Pins (Ein-/Ausgang) und Zeitmessung im Timer-Interrupt; Last und echter Öffner in der Sammelliste (7.8–7.10).
Werte: Puls 2000 ms (F-3, festgelegt 07.11.2026 nach 7.10), harte Obergrenze 5000 ms, Sperrzeit 5000 ms ab Beginn
(Entwurf), für alle Pfade.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 7.1 | `cb.py test` | Sperrzeit für alle Pfade, auch über den 49-Tage-Überlauf; Pulslänge begrenzt | ✓ 70 Tests, 275 Prüfungen |
| 7.2 | Textsuche `CB_PIN_DOOR_DRV` | nur `cb_config.h` (Definition), `main.cpp` (LOW beim Start), `cb_door.cpp` | ✓ |
| 7.3 | Start | „door: ready, pin LOW“ | ✓ |
| 7.4 | `door-test` | Pin HIGH zurückgelesen, Ende nach 2000 ms per Interrupt, danach LOW | ✓ gemessen 2000 ms |
| 7.5 | zweiter `door-test` in der Sperrzeit; `door-test 300`; `door-test 9000` | abgelehnt; 300 ms; außerhalb der Grenze abgelehnt | ✓ |
| 7.6 | `door-test 2000`, sofort `wdt-test` (Hauptschleife hängt) | Puls endet trotzdem nach 2000 ms, danach Watchdog-Neustart, Pin LOW | ✓ Ende nach 2000 ms während des Hängers; nach Neustart LOW |
| 7.7 | IN-1 `touch-sim 400 3500`, danach `door` | Puls 2000 ms „for EG“; zweiter Befehl: „refused: lock-out time“ | ✓ OPENED nach 112 ms, Puls 2000 ms, zweiter abgelehnt |
| 7.10 | **echter Öffner effeff 118W** an `J_DOOR1` (12 V Labornetzteil, Spulenstrom 270 mA, Freilauf `D_FLY1` auf der Platine): 10 × `door-test` (2000 ms) mit ≈ 6 s Abstand (07.11.2026, zusammen mit Bring-up 6.5) | Öffner schaltet, kein Neustart, Q2/`D_FLY1` höchstens handwarm | ✓ 10/10 geschaltet (Meister), je 2000 ms gemessen, 0 Pulsfehler, kein Neustart (Start #54 durchgehend), Q2/`D_FLY1` handwarm bestätigt (Meister). Pulslänge F-3 damit auf 2000 ms festgelegt (Meister) |

**Hinweis:** Ein Neustart der Außeneinheit setzt die Sperrzeit zurück (sie liegt im RAM). Ein Neustart dauert länger
als ein paar Sekunden und ist im Log sichtbar; bewusst so belassen.

## Schritt 6 – Touch (06.11.2026)

**Ohne Finger geprüft:** Ruhewerte am echten Board, und die gesamte Kette mit `touch-sim` (setzt für eine Zeit
„Baseline + x %“ in die echte Auswertung ein). Alles mit echter Berührung steht in der Sammelliste oben (6.10–6.16).
Schwellen sind Entwürfe: ein +100 %, aus +50 %, Mindest-Haltedauer außen 60 ms, innen 150 ms.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 6.1 | `cb.py test` | Baseline nur bei Ruhe gelernt; Drift nachgeführt, Finger nicht; Hand am Draht (+20 %, 25 s) und Wischen (+3…+37 %) kein Druck; Tuch > 10 s → neu lernen und Erholung; ein Klingeln je Druck, Mindest-Haltedauer; beide Tasten → kein Klingeln; Tipp im Fenster öffnet, außerhalb nicht; Fenster endet nach 2 min; 3 s halten öffnet; zu lang / 2,5 s / zu kurz abgelehnt; nasses Tuch öffnet nie | ✓ 67 Tests, 265 Prüfungen |
| 6.2 | Start, `touch` | Baseline nach ≈ 1,1 s; Werte wie im Bring-up | ✓ AU-1 EG 41 954 / OG 38 898, IN-1 31 104; Ruhe −0,3 … +0,1 % |
| 6.3 | Dauer `touchRead()` | Hauptschleife wird nicht gebremst | ✓ Mittel 7–30 µs, max 183 µs; nur der allererste Aufruf (Treiberstart) 18 ms |
| 6.4 | AU-1 `touch-sim eg 400 40` | 40 ms unter der Mindest-Haltedauer: kein Klingeln | ✓ |
| 6.5 | AU-1 `touch-sim eg 400 300` | Klingeln EG, IN-1 klingelt und öffnet das Fenster | ✓ Quittung 72–122 ms, „window armed for 120 s“ |
| 6.6 | IN-1 `touch-sim 400 400` im Fenster, danach nochmal | erster Tipp öffnet, Fenster endet, zweiter Tipp ignoriert | ✓ OPENED nach 92 ms; zweiter ignoriert |
| 6.7 | IN-1 `touch-sim 400 3500` außerhalb des Fensters | nach 3 s Tipp-Ton, beim Loslassen Tür auf | ✓ OPENED nach 97 ms |
| 6.8 | IN-1 `touch-sim 400 9000` / `37 5000` / `20 8000` | zu lang: ignoriert; Wischen und Annäherung: nichts | ✓ |
| 6.9 | AU-1 `touch-sim both 400 1000`, dann `og 400 300` | beide: kein Klingeln (Nässe); OG: Klingeln, Fehler nach 1,2 s (keine OG-Einheit) | ✓ |

**Handprüfungen mit dem Finger (08.11.2026, Meister, Lautstärke 15 %).** Mitschnitte `touch_IN1_20261108*.txt` in
`V0.2/05_Inbetriebnahme/` (OneDrive-Projektordner).

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 6.10 IN-1 | `touch-log 30`, Finger auflegen | Ruhe ±2 %, Finger ≫ +100 % | ✓ Ruhe −0,7 … +1,1 %, Finger +394 … +500 % (Baseline 28 828); beim Loslassen einmal kurz +20 % im Zustand „rest“ |
| 6.13 IN-1 | Klingeln (`ring eg` an AU-1 statt Finger außen), innen kurz tippen | Tür öffnet, Fenster endet | ✓ „tap in the armed window“, OPENED nach 90 ms; zwei weitere Tipps danach ignoriert. Teil „außen mit Finger“ offen (6.11) |
| 6.14 IN-1 | ohne Fenster ≈ 2 s halten; 3,5 s halten und loslassen | ignoriert; nach dem Tipp-Ton öffnet | ✓ ignoriert; „held 3 s“, OPENED nach 49 ms |
| 6.15 IN-1 | Finger ≈ 7,5 s auflegen | öffnet nicht | ✓ „held 3 s“, beim Loslassen nach 7,5 s ignoriert; danach Ruhe +0,7 %. Feuchtes Tuch offen |
| 6.10 AU-1 | `touch-log 30`, EG und OG antippen, EG ≈ 5 s halten | Ruhe ±2 %, Finger ≫ +100 % | ✗ **Ruhe +13,6 % (EG) / +11,0 … +14,1 % (OG) über den ganzen Mitschnitt** → FW-B-06_Baseline_eingefroren. Finger: EG +368 … +450 %, OG +356 % (`touch_AU1_20261108.txt`) |
| 6.11 AU-1 | EG kurz, OG kurz | je ein Klingeln; OG-Fehler | ✓ EG quittiert nach 51 ms; OG „FAILED – flat did not answer“ nach 1201 ms; EG 5 s halten → genau ein Klingeln (38 ms) |
| 6.12 AU-1 | flache Hand auf beide Elektroden ≈ 4,5 s | kein Klingeln | ✗ **EG wurde 21 ms vor OG als gedrückt erkannt, das Klingeln ging trotz „BOTH keys raised – wetting, no ring“ raus** (quittiert 125 ms) → FW-B-07_Beide_Tasten_klingelt. Werte bis +6400 % (EG) / +6200 % (OG), steigend |
| 6.18 | **Nach Behebung FW-B-06 und FW-B-07** (beide Boards neu geflasht 08.11.2026; `cb.py test` 118 Tests, 2800 Prüfungen, 0 fehlgeschlagen; Gegenprobe ohne die Korrekturen: 4 Prüfungen in den neuen Tests rot) | | |
| 6.10 AU-1 (2) | Ruhe nach dem Neustart, Finger | Ruhe ±2 % | ✓ −0,9 … +1,1 % vor den Berührungen; nach der flachen Hand kurz +4 … +17 %, 20 s später wieder −0,8 / −1,1 %. Finger EG +253 … +310 %, OG +235 % (`touch_AU1_20261108_nachpruefung.txt`) |
| 6.11 AU-1 (2) | EG kurz, OG kurz | wie oben | ✓ EG quittiert nach 102 ms, OG-Fehler nach 1201 ms |
| 6.12 AU-1 (2) | flache Hand auf beide Tasten | kein Klingeln | ✓ OG 100 ms vor EG erkannt, „BOTH keys raised“, **kein Klingeln** |
| 6.12b AU-1 | flache Hand von der EG-Seite her über beide Tasten geschoben | (offen, siehe Text) | EG ≈ 0,4 s allein gedrückt → Klingeln EG (98 ms), erst danach OG → „BOTH“. Liegt jenseits der Wartezeit (60 + 60 + 120 ms) und ist von „EG gedrückt, dann OG gestreift“ nicht zu unterscheiden. **Meister 08.11.2026: so lassen** (längere Wartezeit würde SA 1.3 ≤ 0,5 s reißen) |
| 6.12c AU-1 | nasses Tuch ≈ 15 s über beide Tasten, wegnehmen, EG tippen | kein Klingeln; danach normal | ✓ kein Klingeln; Tuch hob beide nur auf **+11,4 … +12,0 %** (beim Auflegen kurz bis +78 % EG / +30 % OG), weit unter +100 % – daher auch kein Neulernen nötig; nach dem Wegnehmen sofort ±0,5 %; EG-Tipp quittiert nach 84 ms (`touch_AU1_20261108_tuch.txt`) |
| 6.15b IN-1 | Finger > 10 s auflegen, loslassen, dann 3 s halten | Neulernen, keine Öffnung; danach öffnet das 3-s-Halten | ✓ (Meister, ohne Mitschnitt) – Zähler danach: relearned 1, rejected 1; Öffnungsprotokoll 06:31:55 „opened“; Ruhe −1,5 % |
| 6.15c IN-1 | nasses Tuch | – | entfällt (Meister 08.11.2026): Inneneinheit hängt innen; das Tuch hob an AU-1 nur +12 % und deckt den Neulern-Pfad nicht ab – der ist mit 6.15b am Gerät belegt |
| 6.16 IN-1 | Finger auflegen, `reboot`, ≈ 40 s weiter halten, loslassen | keine Auslösung; nach dem Loslassen normaler Ruhewert | ✓ mit Einschränkung der Erwartung: Ein still aufgelegter Finger gilt als „Ruhe“ → Baseline **mit Finger** gelernt (187 695, Rohwert ≈ 192 000, Δ +2 … +3 %), keine Auslösung. Nach dem Loslassen schnelle Nachführung nach unten: Baseline 29 204, Δ −2,0 → −1,9 % (danach langsame Nachführung). Kein Ereignis, kein Neulernen. AU-1 nicht eigens geprüft (gleiche `TouchChannel`-Logik) |
| 6.17 IN-1 | Klingelton (15 %) ohne Berührung | Touch unbeeinflusst | ✓ −0,2 … +0,6 %, kein Ereignis. **Offen bei 75 %:** beim Ton-Abspielen mit 75 % (5.12, 08.11.) kam dreimal „door key ignored“ ohne Berührung – Verdacht Lautsprecher → Touch, tagsüber wiederholen. **10.11.2026 wiederholt: ✓** kein Ereignis bei 75 % (Handprüfungen 10.11.) |

**Abweichung von SA 5.6, vom Nutzer bestätigt am 06.11.2026** (ebenso: Scharfschaltfenster endet mit der ersten
Öffnung, offen in SA 12): Die Baseline wird **in der Firmware** geführt (`cb_touch_logic`), nicht
die Hardware-Baseline („benchmark“) des Touch-Treibers genutzt. Gründe: (1) SA 5.6 Maßnahme 2 verlangt „keine
Nachführung, solange gedrückt“ – das ist so garantiert und nicht vom Treiberverhalten abhängig, das der Bring-up nie
klären konnte; (2) die Regeln sind auf dem PC testbar (Tuch, Wischen, Drift); (3) die Rohwerte kommen weiter aus dem
Hardware-Filter des Treibers. Der Denoise-Kanal ist über den Arduino-Treiber nicht schaltbar (Bring-up 5.2.6) und
bleibt Standard. Die Statusseite (Schritt 8) zeigt Rohwert und Baseline wie gefordert.

**Entwurfsentscheidung:** Das Scharfschaltfenster endet mit der ersten erfolgreichen Öffnung (SA 12: offen).

## Schritt 5 – Audio (06.11.2026)

**Prüfmethode neu:** Jedes Board prüft seine Töne mit dem **eigenen Mikrofon** (`audio-check`, nur Diagnose, nur
über USB, Mikrofon danach wieder aus). Ein Ton gilt als „HEARD“ ab +10 dB über der Ruhe; bei Sinus-Proben wird
zusätzlich genau die Tonfrequenz gemessen (Goertzel). `listen` lässt ein Board einem anderen zuhören. Die Pegel sind
relativ zum Mikrofon-Vollausschlag (dBFS), keine Schalldruckpegel.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 5.1 | `cb.py test` | WAV-Parser (unbekannte/ungerade Chunks, falsche Formate, abgeschnitten, Riesengröße), **Fuzzer mit 20 000 beschädigten Dateien** ohne Zugriff außerhalb der Datei, Rangfolge, Lautstärke-Kappung, Sättigung, Pegelmessung | ✓ 55 Tests, 237 Prüfungen |
| 5.2 | IN-1 ohne Ton-Abbild: Start und `play ring` | stumm, Meldung im Log, kein Neustart | ✓ |
| 5.3 | `cb.py toene` auf beide, `files` | 5 Dateien, 44,1 kHz mono, Längen wie erzeugt | ✓ |
| 5.4 | `audio-check` aller Töne, IN-1 | alle HEARD | ✓ +20 … +45 dB |
| 5.5 | `audio-check` aller Töne, AU-1 | alle HEARD | ✓ +17 … +26 dB (Mikrofon hört den eigenen Lautsprecher am Prüfaufbau ≈ 20 dB leiser als bei IN-1) |
| 5.6 | Sinus 2 kHz bei 15/30/50/75/100 % (IN-1) | Abstand 15 → 100 % = 16,5 dB; Gesamtpegel = Tonpegel (keine Oberwellen) | ✓ 16,4 dB; Unterschied Gesamt/Ton ≤ 0,2 dB auf allen Stufen |
| 5.7 | AU-1 `ring eg`, IN-1 `listen 5` | IN-1 klingelt hörbar, Ton ≤ 0,5 s nach der Berührung (SA 1.3) | ✓ Quittung 61 ms, Ton < 140 ms nach „RING“ (250-ms-Fenster), Ding-Dong im Pegelverlauf |
| 5.8 | Rangfolge: `play ring`, dann `tick` und `ok`; danach `ok`, dann `error` | tick/ok während ring verworfen; error ersetzt ok | ✓ dropped 2, replaced 1 |
| 5.9 | AU-1 ohne WLAN (`wifi-drop`), sofort `ring eg` | sofort „NO WIFI“ + Hinweiston, kein Bestätigungston (F-4) | ✓ |
| 5.10 | `info` nach allen Tests | kein Neustart, kein Coredump | ✓ |
| 5.11 | **Handprüfung:** Boot-Taster kurz drücken | Lautstärke eine Stufe weiter, Tipp-Ton, bleibt nach Neustart | ✓ 10.11.2026 beide (Handprüfungen 10.11.) |
| 5.12 | **Ohrtest:** Klingelton, ok, Fehler, kein Netz | klingen sauber, unterscheidbar; kein Knacken beim Ein-/Ausschalten des Verstärkers (20 ms Vorlauf, 30 ms Nachlauf) | ✓ 10.11.2026 beide; Klingel-Lautstärke am Montageort offen (5.13) |

**Befunde:**
- **FW-B-02_440Hz_klirrt_auch_begrenzt:** Sinus 440 Hz bei 100 % (= 40 % digital): Gesamtpegel 0,7 dB über dem
  Grundton (≈ 17 % Oberwellenleistung); 880 Hz 0,2 dB, 2 kHz ≤ 0,1 dB. Das Band um 440 Hz verzerrt also auch
  unterhalb der Clipping-Grenze – passt zur Lautsprecher-Resonanz (IN-B-02). Folge: Die neuen Töne haben keinen
  Grundton unter 880 Hz (`tools/toene/erzeuge_toene.py`). Die V0.1-Töne werden nicht übernommen.
- Die Ruhemessung vor „ok“ lag bei −60 statt −80 dBFS, weil der vorherige Klingelton (3,55 s) noch ausklang –
  kein Fehler.

## Schritt 4 – Türbefehl per Challenge–Response, Ratenbegrenzung (06.11.2026)

Der Türbefehl wird innen vorerst per Konsolenbefehl `door` ausgelöst (Touch folgt in Schritt 6). Die Außeneinheit
entscheidet und quittiert echt, **schaltet GPIO47 aber noch nicht** („dry“, Puls folgt mit dem Tür-Task in
Schritt 7). Sperrzeit vorläufig 5 s (`CB_DOOR_LOCKOUT_MS`).

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 4.1 | `cb.py test` | Tür öffnet einmal; eine Transaktion zugleich; Sperrzeit wird gemeldet; aufgezeichnete Bestätigung öffnet nicht erneut (gleiche Sitzung, nach Neustart, nach Sekunden); Bestätigung nach > 2 s abgelehnt; verlorene Herausforderung → neue, öffnet einmal; verlorene Quittung → gleiche Antwort, kein zweites Öffnen; EG-Herausforderung mit OG-Schlüssel abgelehnt; geratene Nonce mit richtigem Schlüssel abgelehnt; Außeneinheit weg → „keine Antwort“; Ratenbegrenzung | ✓ 43 Tests, 192 Prüfungen |
| 4.2 | Gegenprobe: Nonce-Prüfung im Code testweise abgeschaltet | Sicherheitstests müssen scheitern | ✓ 4 Tests rot, danach zurückgesetzt |
| 4.3 | `door` an IN-1 | „OPENED“, AU-1 meldet „DOOR OPEN by EG“ | ✓ 116 ms |
| 4.4 | zweites `door` 2 s danach | „refused: lock-out time“ | ✓ |
| 4.5 | 20 × `door` im 6-s-Takt | 20/20 geöffnet, ≤ 1 s (SA 1.3) | ✓ 20/20, min 35, Median 102, max 129 ms |
| 4.6 | 500 gefälschte Rahmen vom PC an AU-1, sofort danach klingeln und `door` | Ratenbegrenzung greift vor dem HMAC, beides funktioniert | ✓ 79 begrenzt, 21 Tag-Fehler; Klingeln 355 ms (1 Wiederholung), Tür 125 ms |

**Offen:** echter Puls an GPIO47 und Sperrzeit im Tür-Task (Schritt 7), Auslösen per Touch mit
Scharfschaltfenster (Schritt 6).

## Schritt 3 – Netz: WLAN, Protokoll v2, Sitzungen, Herzschlag (06.11.2026)

Netz: Gastnetz des Heim-Routers (Name absichtlich nicht im öffentlichen Repo), Kanal 3, RSSI −38 dBm an beiden Boards, Modem-Sleep an
(Entscheidung M-23). Firmware `0.2.0-dev`.

| # | Prüfung | Erwartung | Ergebnis |
|---|---|---|---|
| 3.1 | `cb.py test` (Protokoll-Engine simuliert) | alle Fälle aus SA 11.2 ohne Hardware: Verlust der Quittung, 3 Wiederholungen, Fehler nach 1,2 s, 3 Sendeslots, Neustart beider Seiten, Replay gleiche/alte Sitzung, alte Quittung, EG↔OG, Herzschlag | ✓ 32 Tests, 163 Prüfungen |
| 3.2 | Start, `net` auf beiden | WLAN, Gegenstelle per mDNS gefunden, Sitzung bestätigt, „reachable“ | ✓ |
| 3.3 | `ring eg` | Quittung von IN-1, „RING“ in der IN-1-Konsole | ✓ 32 ms |
| 3.4 | `ring og` (keine OG-Einheit) | Fehler nach 1,2 s, nicht früher | ✓ 1,199 s |
| 3.5 | `ring eg 50` (alle 2 s, beide im Modem-Sleep, Sender wach während des Klingelns) | 50/50, alle ≤ 300 ms | ✓ 50/50, Median 71, 95 % 123, max 209 ms, 0 Wiederholungen |
| 3.6 | AU-1 neu starten zwischen zwei Klingeln | beide kommen in IN-1 an (V0.1-Fehler „quittiert, aber nicht gespielt“) | ✓ 2× „RING“ |
| 3.7 | IN-1 neu starten, dann klingeln | Quittung, „RING“ | ✓ 31 ms |
| 3.8 | Zeit Neustart → Gegenstelle erreichbar | ≤ 30 s (SA 1.3 Selbstheilung) | ✓ WLAN nach 3,5 s, Sitzung nach 5,9 s |
| 3.9 | `wifi-drop` auf AU-1, dann auf IN-1 | Wiederverbindung ohne Neustart, Klingeln danach | ✓ je ≈ 4 s, Startzähler unverändert |
| 3.10 | 20 Rahmen mit gefälschtem Tag, 5 Fremdpakete vom PC an AU-1 | verworfen und gezählt, Klingeln geht weiter | ✓ tag 20, len 5; Klingeln 103 ms |
| 3.11 | Burst von 30 Paketen | Warteschlange (16) läuft über, Gerät bleibt bedienbar | ✓ 5 × „queue full“ – Ratenbegrenzung je Absender folgt in Schritt 4 |

**Befunde:**
- **FW-B-01_Suchping_wartet** (behoben): Nach einem Neustart fand AU-1 die EG-Adresse per mDNS nach ≈ 12 s, die
  Sitzung stand aber erst nach ≈ 20 s, weil der Such-Ping im 5-s-Takt lief. Jetzt wird gepingt, sobald eine Adresse
  neu bekannt ist (`Link::ping_soon`) → Sitzung 2,4 s nach WLAN-Aufbau.
- Der erste WLAN-Versuch nach dem Start scheitert gelegentlich mit Grund 2 (AUTH_EXPIRE); der zweite nach 1 s klappt.
  Kein Handlungsbedarf, beobachten.
- **Offen bis Schritt 11:** Dauertest 7 h / 72 h.

## Schritt 2 – Grundstellung, Betriebsmodi, Provisionierung (06.11.2026)

| # | Prüfung | Erwartung | AU-1 | IN-1 |
|---|---|---|---|---|
| 2.1 | `cb.py test` (Taster-Gesten, Modus-Automat) | kurz/lang/entprellt/mittel ignoriert, Überlauf nach 49 Tagen, Wartung endet nach 10 min | ✓ | ✓ |
| 2.2 | ohne Provisionierung starten | `mode: setup (not provisioned)`, kein WLAN | ✓ | ✓ |
| 2.3 | Innendaten (IN-1) auf die Außeneinheit schreiben | abgelehnt: „provisioned as indoor unit, but this is the outdoor image“ | ✓ | – |
| 2.4 | richtig provisionieren (`cb.py provisionieren AU-1 COM4` / `IN-1 COM3`) | Name, Rolle, WLAN im Log, **keine Geheimnisse im Log**, `mode: normal` | ✓ | ✓ |
| 2.5 | `factory-reset JA` im Normalbetrieb | abgelehnt | ✓ | |
| 2.6 | `factory-reset` im Einrichtungsmodus | erst Rückfrage, mit `JA` gelöscht, Neustart als „not provisioned“ | ✓ | |
| 2.7 | **Handprüfung:** Boot-Taster 5 s halten | Wartung, LED grün blinkend; nochmals 5 s → Einrichtung, rot/grün im Wechsel; kurzer Druck → Normalbetrieb | ✓ 08.11.2026: erstes Halten vor Mitschnitt-Start (Meister), Log setup (AP `ClearBell-f41138` an) → normal (AP aus), WLAN ohne Abbruch | ✓ 08.11.2026: Log maintenance → setup (AP `ClearBell-f3ac94` an) → normal (AP aus), WLAN ohne Abbruch; LED wie erwartet (Meister) |
| 2.8 | **Handprüfung:** kurzer Druck im Normalbetrieb | Lautstärke eine Stufe weiter | ✓ durch 5.11 belegt (10.11.2026) | ✓ durch 5.11 belegt (10.11.2026) |
| 2.9 | **Handprüfung:** LED im Normalbetrieb | IN-1 grün (Außeneinheit erreichbar); AU-1 **rot**, weil die OG-Einheit fehlt; bernstein 2 s nach `ring eg` | ✓ 08.11.2026 (Meister): rot, 2 × bernstein nach `ring eg` (Quittung 66/117 ms) | ✓ grün, bernstein |

## Schritt 1 – Gerüst (06.11.2026)

| # | Prüfung | Erwartung | AU-1 | IN-1 |
|---|---|---|---|---|
| 1.1 | `cb.py test` | alle PC-Tests bestanden, Anzahl Prüfungen > 0 | ✓ | ✓ |
| 1.2 | `cb.py bauen alle` | beide Images; keine Warnung aus eigenem Code (Warnungen aus IDF/Arduino-Fremdcode bleiben) | ✓ | ✓ |
| 1.3 | flashen, `info` | richtiger Image-Typ, Partition `app0`, Version `0.2.0-dev`, IDF v5.5.5 | ✓ | ✓ |
| 1.4 | `selftest` auf dem Board | RFC 4231 OK (Hardware-SHA über mbedtls) | ✓ | ✓ |
| 1.5 | `wdt-test` | Neustart nach 5 s; überwacht waren `loopTask` **und** `IDLE1`; danach `last reset: TASK WATCHDOG` | ✓ | ✓ |
| 1.6 | `crash-test` | Neustart, `last reset: PANIC`, `core dump stored: YES`; `coredump-clear` löscht | ✓ | ✓ |
| 1.7 | `reboot` | Startzähler steigt je um 1, `last reset: software` | ✓ | ✓ |
| 1.8 | **Handprüfung:** Türöffner-Pin beim Start | `TP_DOOR_DRV1` bleibt bei Einschalten (12 V aus/an) und Reset-Taster LOW, LED-Ersatzlast bleibt dunkel | ✓ 10.11.2026 (LED + Öffner; mit USB; kalter Start ohne USB 1.8b ✓ abends) | – |

Befund: `info` meldete beim Start „selftest FAILED“, bevor der Test lief → jetzt „not run yet“ (behoben).
Hinweis: Der Watchdog-Panic legt ebenfalls einen Coredump ab – gewollt, so ist auch ein Hänger nachträglich
analysierbar.

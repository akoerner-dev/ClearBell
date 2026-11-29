# Changelog – ClearBell-Firmware V0.2

Versionen nach SemVer; `version.txt` ist die Quelle. Solange die Portierung läuft, heißt die Version
`0.2.0-dev`, und jeder abgeschlossene Portierungsschritt bekommt hier einen Eintrag.

## 0.2.0-dev (in Arbeit)

### HTTPS auf dem Gerät (28.11.2026, R29)

- **Status- und Wartungsseite über HTTPS:** Jede Einheit erzeugt beim ersten Start ihr eigenes Schlüsselpaar und
  Zertifikat (ECDSA P-256, `clearbell-<Gerätenummer>.local`); der Schlüssel verlässt den Chip nie und liegt im
  verschlüsselten Speicher, der Werksreset behält ihn. Beim ersten Aufruf je Browser kommt einmal eine Warnung; die
  Einrichtungsseite erklärt vorher, was zu tippen ist.
- **HTTP nur noch, wo nötig:** im Einrichtungs-WLAN (Captive Portal) und für das versiegelte Kopplungsangebot der
  Außeneinheit. Aus dem Heimnetz leitet HTTP lesende Aufrufe auf HTTPS um und lehnt schreibende ab.
- **Fingerabdruck:** 16 Zeichen klein auf dem Etikett und auf der Statusseite (System) – freiwillig zum Vergleichen.
  Konsole `cert`; `cb.py fingerabdruck <port>` trägt ihn für bestehende Einheiten nach.
- **PC-Werkzeuge** sprechen HTTPS und prüfen den Fingerabdruck aus der Anlagendatei.
- **FW-B-38_HTTPS_startet_nicht (29.11.):** Am Gerät lief der HTTPS-Server zuerst nicht, weil die IDF-Option für
  Session-Tickets fehlte und `httpd_ssl_start` den ganzen Server ablehnte. Option eingeschaltet; Session-Tickets werden
  nur noch angefordert, wenn die Option da ist, und die Logzeile nennt den Fehlergrund.

### Sammeltermin Teil 4 (27.11.2026, FW-B-37)

- **Kopplungsliste (FW-B-37):** Eine gekoppelte Einheit, die nicht antwortet, steht jetzt gelb als „gekoppelt, nicht
  erreichbar“ statt grün „gekoppelt“ (Außeneinheit je Wohnung, Inneneinheit für die Außeneinheit). Taucht eine
  gekoppelte Inneneinheit in der Suche als ungekoppelt auf, sagt die Seite, dass sie zurückgesetzt wurde und neu
  gekoppelt werden muss.

### Sammeltermin Teil 3 (24.11.2026 abends, FW-B-35, FW-B-36)

- **WLAN-Probe (FW-B-35, FW-B-36):** Die Probe über den Zugangspunkt brach bisher sofort ab – erst am eigenen
  Abbruch des laufenden Verbindungsversuchs (Grund 36), danach an einem Zeitvergleich, der rückwärts lief. Jetzt
  werden falsches Passwort, „nicht gefunden“ und „verbunden“ wirklich unterschieden.
- **Erfolgsmeldung:** Neben der Adresse steht der Name `clearbell-<Gerätenummer>.local` als zweiter Link, falls der
  Router nach dem Neustart eine andere Adresse vergibt.

### Befunde aus dem Sammeltermin (24.11.2026, FW-B-27 bis FW-B-34)

- **Handys (FW-B-34):** Die Test-Nachricht hat einen Knopf „Ja, angekommen“; die Statusseite zeigt, ob er gedrückt
  wurde (der einzige Beweis über die ganze Kette). Derselbe Handyname noch einmal ergibt den bestehenden Link statt
  eines neuen Schlüssels. Das Abo heißt in ntfy „ClearBell <Wohnung> · <Handy> <Kennung>“, die Kennung steht auch auf
  der Seite. Ungültig gewordene Abos (Handy entfernt, Kopplung entfernt, Werksreset) bekommen eine
  Abschiedsnachricht.
- **Entkoppeln (FW-B-32):** Die Außeneinheit sagt der Inneneinheit vorher Bescheid (neues Ereignis `Unpaired`); die
  meldet danach keinen Ausfall mehr an die gelöschten Handys.
- **Rückmeldungen (FW-B-28, FW-B-33):** Bestätigung eines Update-Schlüssels mit Ton und Meldung auf der Seite; die
  Seite lädt nach Koppeln und Entfernen selbst neu.
- **Einrichtung (SW-Entscheid_Adresse_in_Erfolgsmeldung):** Über den Zugangspunkt wird das WLAN erst probiert; falsches
  Passwort und „nicht gefunden“ werden getrennt gemeldet, bei Erfolg zeigt die Seite die echte Adresse als Link.
- **FW-B-27:** Das Warten auf den Boot-Taster blinkt doppelt grün statt rot-gelb. **FW-B-29:** Nach einem WLAN-Ausfall
  der Inneneinheit selbst kommt eine zusammenfassende Meldung statt eines einzelnen „wieder erreichbar“.
  **FW-B-30:** Die Anmeldeaufforderung (401) ist eine kleine Hilfeseite für das Anmeldefenster des Handys.

### TLS-Negativtest (21.11.2026, R35, SA 10.3)

- **FW-B-26:** Zertifikate werden jetzt auch gegen ihre Gültigkeitsdaten geprüft (`CONFIG_MBEDTLS_HAVE_TIME_DATE`);
  vorher wurde ein abgelaufenes Zertifikat einer vertrauten Wurzel angenommen. TLS wartet dafür auf die NTP-Uhr: der
  Befehlskanal verbindet erst mit gestellter Uhr, ein Push wartet höchstens 10 s.
- Alle HTTPS-Verbindungen holen ihre TLS-Einstellung aus einer Funktion; neuer Testbefehl `tls-probe <https-URL>`.

### Sicherheitskatalog Phase 2 (14.11.2026, Entscheidungen R30–R33)

- **VK-02 (R30):** Der Zugangspunkt, der nach 5 min ohne WLAN von selbst aufgeht, erlaubt nur noch den WLAN-Wechsel
  und bleibt höchstens 30 min je WLAN-Verlust offen; Werksreset, Klingeltaste, Name und Kopplung nur in der
  Einrichtung (Taster). Ist ein eigenes Passwort gesetzt, fragt er danach. „Über den Zugangspunkt“ verlangt auch eine
  Gegenstelle im AP-Netz (RV-16). PMF „required“, wo der Router es kann (einmal gelernt je WLAN).
- **VK-03 (R31):** Koppeln und Entfernen – auch die erste Kopplung einer freien Wohnung – nur noch in der Wartung per
  Boot-Taster an der Außeneinheit oder in der Einrichtung. Die Wartung, die eine Inneneinheit öffnet, erlaubt nur
  Töne, Update und Pulslänge; die Statusseite zeigt das an.
- **VK-04 (R32):** Eigener Update-Schlüssel und „nur eigener“ werden auf der Statusseite nur vorgemerkt und erst mit
  einem kurzen Druck auf den Boot-Taster der Einheit innerhalb von 60 s wirksam (LED blinkt schnell gelb; seit
  FW-B-27 doppelt grün).
- **VK-05 (R33):** Eigenes Passwort mindestens 10 Zeichen (gespeicherte kürzere gelten weiter); falsche Passwörter
  sperren nur noch ihren Absender, mit steigender Sperrzeit, kaputte Anfragen zählen nicht; Passwortwechsel nimmt den
  Etikett-Code auch mit Strichen oder klein geschrieben.

### Sicherheitskatalog Phase 1 (14.11.2026, Review vom 13.11.)

- **VK-01:** Entfernen oder Ersetzen der Kopplung einer Wohnung löscht deren Handys auf beiden Einheiten; eine
  Wohnung ohne Kopplung bekommt keine Pushes und öffnet nichts. Nach einer Neukopplung Handys neu hinzufügen.
- **VK-07:** Gegenstellen-Adresse nur aus frischen echten Rahmen gelernt, Antworten an die Absenderadresse, bei
  Unerreichbarkeit/WLAN-Verlust wieder per mDNS gesucht (Router-Reset); wiederholter Door-Request bekommt dieselbe
  Challenge; eigener Ratentopf und eigene Warteschlange für bekannte Gegenstellen, Deckel für alle Unbekannten.
- **VK-06:** Schreibende Web-Anfragen nur mit `X-ClearBell: 1` von der eigenen Seite (CSRF/DNS-Rebinding);
  Anfragekörper mit Frist (kein Festhalten des Webserver-Tasks); falsche Kopplungsangebote sperren nur ihren
  Absender. Die PC-Werkzeuge senden die Kopfzeile mit.
- **VK-08 (Teil 1):** Schlüsselzwischenwerte werden auf allen Pfaden gelöscht (`secure_zero`), Kopplungsbestätigung
  in konstanter Zeit und mit geprüftem Rückgabewert, Labels zentral in `cb_labels.h`; eine nie fehlschlagende
  Testprüfung repariert.
- **VK-08 (Teil 2):** Berechtigungsmatrix `cb_access` – alle Rechte der 25 Web-Endpunkte in einer Tabelle mit
  Test über alle Betriebsarten; die Handler fragen nur noch sie (Verhalten unverändert, Texte gleich).
- Werkzeuge (Phase 0): Testbauten unsigniert, Konsolen-Log ohne Geheimnisse, `tools/geheim.py`.

### Härtung Stufe B: IN-2 gebrannt (13.11.2026)

- Erstes Board mit NVS-Schlüssel im eFuse (IN-2, Freigabe des Meisters); Speicher übernommen und verschlüsselt, keine
  Geheimnisse mehr im Klartext im Flash. IN-1 und AU-1 weiter ungebrannt.

### Härtung Stufe B vorbereitet (12./13.11.2026, nichts gebrannt)

- NVS-Verschlüsselung mit HMAC-Schlüssel in eFuse KEY0 (`main/cb_nvs_secure`): ein Image für gebrannte und ungebrannte
  Boards; gebrannt wird nur mit `haertung nvs-schluessel BRENNEN <Gerätenummer>` über USB (Schlüssel entsteht auf dem
  Chip, HB-E1); beim ersten Start mit Schlüssel wird die bestehende Einrichtung übernommen (HB-E2).
  `CONFIG_NVS_ENCRYPTION` bleibt bewusst aus (würde selbst brennen).
- Update-Seite lehnt Firmware unterhalb der Sicherheitsversion im eFuse mit Klartext ab (Anti-Rollback, HB-E3).
- Konsole `haertung`, `nvs-liste`; Statusseite (Diagnose → System): „Speicher verschlüsselt“, „Sicherheitsstufe“.
- Testbauten `cb.py bauen innen-hbtest` (Softwareschlüssel + eFuse-Nachbildung) und `innen-hbemu` (nur Nachbildung).

### Handy hinzufügen ohne Wiederholung (12.11.2026, FW-B-23)

- Nach „Hinzufügen“ lädt die Handy-Liste sofort neu; der ntfy-Link bleibt stehen, darunter „Test an ‹Handy› senden“
  und der Hinweis, das Handy nicht neu hinzuzufügen (das machte den ersten Link ungültig). `/phone/add` und
  `/phone/link` geben die Handy-Kennung mit zurück.

### Wohnungsnamen frei wählbar (12.11.2026, FW-B-21, R28)

- Jede Wohnung hat einen **freien Namen** (≤ 24 Zeichen, Umlaute erlaubt), eingegeben an der eigenen Inneneinheit:
  auf der Einrichtungsseite oder in der Wartung auf der Statusseite (Karte „Kopplung“). Er steht in der Push
  „Es klingelt – ‹Name›“, im ntfy-Abo, auf beiden Statusseiten und in der Kopplungsliste; ohne Namen „Wohnung oben“/
  „Wohnung unten“.
- Die Einrichtungsseite fragt nach der **Klingeltaste** (oben/unten) statt nach EG/OG. Intern bleiben EG (unten) und
  OG (oben) mit denselben Werten auf dem Funk.
- Neues Event `FlatName` (innen → außen, nach jedem Start und jeder Änderung), mDNS-Eintrag `name`, Endpunkt
  `/flat/name`, Konsole `setup-name`; `cb.py status` zeigt die Namen.
- Warnung „unbenutztes `flat_txt`“ behoben.

### Fern-Öffnen nach R27 (12.11.2026)

- **Nur noch die App ntfy** (FW-B-16, löst R20 ab): Die Klingel-Push trägt einen ntfy-Knopf „Tür öffnen“, der
  „CBR2 ‹Token›“ selbst an das Befehls-Topic des Handys schickt. Keine Handy-Signatur, kein HTTP Shortcuts mehr.
- **Je Handy ein geheimes Topic-Paar** aus einem 256-bit-Schlüssel (HMAC-SHA256, „cb“ + 128 bit); Token je Handy und
  Klingeln, 5 min, einmalig; nach einer Öffnung sind alle Tokens der Wohnung verbraucht. Bestätigungs-Push an alle
  Handys der Wohnung.
- **Beide Wohnungen** (FW-B-22): Handys auf der Seite der eigenen Inneneinheit, je bis 4; Klingeln an EG nur an die
  EG-Handys, an OG nur an die OG-Handys. Neue Endpunkte `/phone/test` und `/phone/link`; Kurzbefehl-Download entfällt.
  Bestehende Handys ohne Wohnung gelten als EG; ein Handy ohne Schlüssel auf der Inneneinheit (alte Einrichtung) muss
  neu hinzugefügt werden.
- **Ausfallmeldung** (FW-B-17): Jede Inneneinheit meldet ihren Handys „Außeneinheit nicht erreichbar“ (≈ 2 min nach
  dem Ausfall) und „wieder da (Ausfall etwa N min)“; 3 min Ruhe nach dem eigenen Start.
- Werkzeuge: `fern-handy-web` und `fern-test` (Knopf drücken wie das Handy, `--fremd`, `--replay`, `--nochmal`) für R27.
- FW-B-15 (kryptischer Import-Link) ist damit gegenstandslos.

### Statusseite neu, kleine Befunde (12.11.2026)

- **Status- und Einrichtungsseite neu gestaltet:** Kopfzeile mit Modus, Übersichtskacheln, Karten, aufklappbare
  Diagnose, Einblendungen statt Textzeilen; weiter ohne fremde Dateien (CSP), hell/dunkel. Seite 35,6 KB.
- FW-B-09 (leere Kartenkästen), FW-B-10 (Dateiname vorne kürzen), FW-B-12 (Meldung verschwindet), FW-B-13
  („Gerätecode“ statt „Etikett-Passwort“) mit der neuen Seite behoben.
- **FW-B-11_Build-Datum_veraltet:** eigener Bau-Zeitstempel bei jedem Bau (`main/build_stamp.cmake`) für `info` und
  Statusseite.
- **FW-B-14_Geraetecode_mit_Strichen_abgelehnt:** Anmeldung nimmt den Gerätecode auch mit „-“/Leerzeichen und klein
  geschrieben, solange kein eigenes Passwort gesetzt ist.

### Werkzeuge: Werksschritt für weitere Boards (12.11.2026)

- **FW-B-18_Neues_Board_bleibt_im_Download-Modus:** `cb.py werk` prüft am Ende, ob die Firmware auf der Konsole
  antwortet, versucht sonst einen Watchdog-Reset und meldet andernfalls „USB ab- und wieder anstecken“ (Exit-Code 2).
- **FW-B-19_Anlagendatei_ohne_Geraetecode:** `werk --name X` trägt Gerätenummer und Gerätecode in die Anlagendatei ein,
  wenn X dort steht; `anlage-einheit X eg|og` übernimmt beides aus dem Werksregister, wenn `werk` schon lief.
- **FW-B-20_Werkzeug_meldet_sich_mehrfach_an:** `status`, `update`, `ton-hochladen` und `fern-*` melden sich bei
  falschem Passwort nur noch einmal an (vorher 5 Versuche → 30-s-Sperre) und nennen `anlage-webpasswort` als Abhilfe.
- **Etikett (10a.13):** Format Avery Zweckform 3657 (48,5 × 25,4 mm), Code ohne Trennzeichen; `werk` erzeugt das
  Etikettbild, neuer Befehl `cb.py etiketten [<Nummer> …] [--ab N] [--rahmen]` erzeugt den A4-Druckbogen (PDF).
- `anlage-webpasswort <Einheit>` fragt das Passwort verdeckt ab und prüft danach die Anmeldung.
  Firmware unverändert.

### Schritt 10d – Signierte Updates (10.11.2026, R26)

- **Nur signierte Updates:** Das Upload muss einen Signatursektor im Format Secure Boot v2 (RSA-3072, RSA-PSS) tragen;
  angenommen wird, wenn mindestens ein Block zu dieser Datei gehört, von einem vertrauten Schlüssel stammt und gültig
  ist (`cb_update_sig.h`). Vertraut werden zwei **Herstellerschlüssel** (`cb_update_keys.h`: Haupt, Ersatz offline)
  und auf Wunsch ein **eigener Schlüssel** des Besitzers (Wartung, Karte „Einstellungen“ → „Update-Schlüssel“,
  Konsole `update-owner`), optional „nur eigener Schlüssel“. Werksreset entfernt den eigenen Schlüssel.
- **Versionsschutz:** ältere Version nur mit „ältere Version zulassen“ (`PUT /update?older=1`, `cb.py update --aelter`).
- Gerät: SHA-256 läuft beim Empfang mit, RSA über mbedtls; das Image muss vor dem Signatursektor enden. Selbsttest
  `sig_selftest` (Vektor aus `espsecure.py`) bei jedem Start, ≈ 0,25 s. PC-Tests mit eigener RSA-Referenz.
- Werkzeuge: `cb.py schluessel-erzeugen`, `signieren` (macht `bauen` selbst), `besitzer-schluessel`,
  `signatur-testvektor` (`tools/signatur.py`). Release-Datei `clearbell-<Version>-<Einheit>.bin`.
- **FW-B-08_Version_nicht_neu_gelesen:** CMake liest `version.txt` jetzt bei jeder Änderung neu
  (`CMAKE_CONFIGURE_DEPENDS`); vorher behielt das Image nach einer Änderung die alte Version.
- 127 Tests / 2865 Prüfungen. USB-Flashen bleibt ungeprüft (physischer Zugang = Stufe C).

### Touch-Befunde aus den Handprüfungen, Dauertest (08.11.2026)

- **FW-B-06_Baseline_eingefroren:** Ein ruhiger Versatz zwischen +5 und +50 % (Schwankung ≤ 2 %) wird nach 30 s als
  neue Baseline übernommen (`kOffsetAdoptMs`); vorher blieb AU-1 stundenlang bei +11 … +14 % stehen. Log „steady
  offset taken over“, Zähler in `touch`.
- **FW-B-07_Beide_Tasten_klingelt:** Das Klingeln wartet nach der Mindest-Haltedauer noch 120 ms
  (`kBellBothGuardMs`); steigt die andere Taste in der Zeit über +50 %, gilt es als „beide“ → kein Klingeln. Eine
  flache Hand hatte EG 21 ms vor OG erkannt und geklingelt. Langsames Drüberschieben (≈ 0,4 s) klingelt weiter
  (Meister: so lassen).
- Neue PC-Tests (5), 118 Tests / 2800 Prüfungen. `tools/dauertest.py` (lautloser Dauertest), 7 h bestanden.
- **Statusseite:** Karte „Einstellungen“ (`POST /settings`): Lautstärke in jedem Modus, Probeton, LED-Abgleich und
  Pulslänge nur in der Wartung; `settings` im JSON. Akzent Dunkelgrün, Handy-Layout (einspaltig unter 640 px,
  große Bedienflächen), Spaltenabstand in Tabellen. Update per Browser auf beiden Einheiten geprüft (10.9).
- **Eigenes Passwort der Statusseite** (Produktreife 8): Wartung → Karte „Einstellungen“, verschlüsselt übertragen
  (`password_change_open/seal`, `/settings/pw-nonce`, `/settings/password`), Konsole `web-pass`, leer = Etikett,
  Werksreset = Etikett. Seite hört bei 401/429 auf abzufragen (sonst hielte ein alter Tab die Sperre aufrecht).
  PC-Werkzeuge: `cb.py anlage-webpasswort <Einheit> <pw>|label`. `max_uri_handlers` 16 → 24. 120 Tests.

### Türöffner am echten Gerät (07.11.2026)

- **Pulslänge 2000 ms festgelegt** (Entscheidung F-3) nach 10 Pulsen am effeff 118W (12 V, 270 mA, Testprotokoll 7.10). Wert
  unverändert, nur Kommentar in `cb_door_logic.h` und `door-status`-Text („pulse fixed F-3, lock-out draft“).

### Schritte 10, 10a–10c – Updates und Inbetriebnahme ohne PC (06.11.2026, Verkaufsabsicht)

- **10 Updates:** `PUT /update` in der Wartung (Statusseite, `cb.py update`); Image-Kopf geprüft (ESP32-S3, Projekt,
  Einheitentyp aus `Version+aussen|innen`), SHA-256 durch `esp_ota_end`; Probezeit: bestätigt nach ≥ 60 s mit
  Selbsttest, WLAN, Webserver und den vorher erreichbaren Gegenstellen, sonst Rückfall nach 5 min; Absturz →
  Bootloader-Rückfall. Testfehler `update-fault`. Kein Signaturschlüssel (R25). Timer-Interrupt des Türpulses IRAM-sicher.
- **10a Werk ↔ Käufer:** `fctry` nur noch Gerätecode (Werksschritt `cb.py werk`, Etikett mit QR); Käuferdaten in
  `cb_user`; alte Daten (Schema 1) einmalig übernommen. Einrichtungs-WLAN `ClearBell-<Nr>` mit Captive Portal und
  Einrichtungsseite (WLAN-Liste, Wohnung); automatisch nach 5 min ohne WLAN. Werksreset: Taster 15 s in der
  Einrichtung oder Knopf; Werkstöne werden wiederhergestellt, der Gerätecode bleibt.
- **10b Kopplung:** auf der Seite der Außeneinheit per Gerätecode der Inneneinheit (verschlüsselt, bestätigt,
  Sperre nach 5 Fehlversuchen); Ersetzen nur in der Wartung. Eindeutige Namen `clearbell-<Nr>.local`, Dienst
  `_clearbell._udp`. Neuer Protokolltyp *Event*; damit Wartung der Außeneinheit von innen. Pulslänge einstellbar.
- **10c Handys:** auf der Seite der EG-Inneneinheit hinzufügen/entfernen; Schlüssel verschlüsselt im Event zur
  Außeneinheit; ntfy-Link und HTTP-Shortcuts-Import (JSON v92, Einmal-Link); Topics und Kurzbefehl-ID aus dem
  EG-Schlüssel abgeleitet.
- Befunde FW-B-04 (POST-Anmeldung) und FW-B-05 (Webserver ohne Netzwerk-Stack) behoben.

### Schritt 9 – Fern-Öffnen (06.11.2026)

- `cb_remote_logic` (PC-getestet): Einmal-Token 128 bit (5 min, neueste 3), Handy-Signatur
  `HMAC-SHA256(Schlüssel als Text, "CBR1|token|handy")`, Prüfreihenfolge Format → Verfahren → Handy → Token → Alter →
  Signatur, Token erst nach echter Öffnung verbraucht; kleiner JSON-Leser für den ntfy-Stream.
- `cb_remote` (nur außen): Push bei Klingeln an EG (höchstens eine je 30 s, nie bei Messreihen), Befehlskanal als
  JSON-Stream, beides HTTPS mit Zertifikatsbündel; Öffnen über den Tür-Task mit derselben Sperrzeit; Bestätigungs- und
  Neustart-Push; Fern-Öffnungen einzeln im Öffnungsprotokoll; Statusseite und Konsole `remote`, `remote-push`.
- TLS-Puffer im PSRAM (`CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC`).
- Provisionierung: Abschnitt `fern` (Topics, Link-Vorlage, bis 4 Handy-Schlüssel); `cb.py anlage-fern`,
  `anlage-handy`, `anlage-handy-sperren`, `fern-handy-anleitung`, `fern-test`.

### Schritt 8 – Diagnose (06.11.2026)

- Statusseite `cb_status` im eigenen Task des IDF-HTTP-Servers: Funk, Protokoll-Zähler, Touch-Rohwert und Baseline,
  Türöffner, Protokoll der Türöffnungen, Audio, System; deutsch, ohne externe Dateien, auch per `/status.json`.
  Werte liest die Hauptschleife (Momentaufnahme auf Anfrage, 3–5 ms). Keine Tür über das Web (R17).
- Anmeldung mit dem Gerätepasswort per HTTP Digest (`cb_http_auth`, PC-getestet gegen RFC 1321/7616): Nonces mit
  Ablauf, Zähler gegen Replay, URI-Bindung, 30 s Sperre nach 5 Fehlversuchen.
- Protokoll der Türöffnungen `cb_door_log` im NVS (Ringpuffer 32): innen jeder eigene Türbefehl mit Zeit und
  Ergebnis; außen Innentasten-Öffnungen nur als Summe, Service-Pulse einzeln (SA 6.4). Uhrzeit per NTP.
- Ton-Upload `PUT /ton/<name>` nur in der Wartung: Zwischendatei → WAV-Prüfung → Umbenennen, während kein Ton
  spielt (SA 6.3).
- Status-LED per PWM, grün gedimmt (Entwurf 40 %), Konsole `led-balance`.
- Konsole `web`, `doorlog`, `button-sim long|short`; `cb.py status`, `cb.py ton-hochladen`,
  `cb.py anlage-zeigen --passwort`.

### Schritt 7 – Tür-Task (06.11.2026)

- `cb_door` ist der einzige Eigentümer von GPIO47: Puls starten im Task, beenden im gptimer-Interrupt (auch bei
  hängender Schleife), Obergrenze 5 s, Pin als Ein-/Ausgang mit Rücklesen, Fehler → Zwangs-LOW und Log.
- Sperrzeit 5 s ab Beginn für alle Pfade (`cb_door_logic`, PC-getestet), Türbefehl innen löst jetzt echten Puls aus.
- Konsole `door-test [ms]` (Trockentest über USB), `door-status`.

### Schritt 6 – Touch (06.11.2026)

- `cb_touch_logic`: Baseline in der Firmware (Lernen nur bei Ruhe, langsames Nachführen, eingefroren bei Druck,
  Neulernen nach 10 s Auflage), Hysterese +100 / +50 %, Mindest-Haltedauer außen 60 ms / innen 150 ms.
- Außen: ein Klingeln je Druck, beide Tasten zugleich = Nässe → kein Klingeln.
- Innen: Auslösen beim Loslassen; Scharfschaltfenster 2 min nach Klingeln an dieser Wohnung (endet mit der ersten
  Öffnung), sonst 3 s halten mit Tipp-Ton; zu lange / Auflage → nichts (R18, M-34).
- Konsole `touch`, `touch-log`, `touch-relearn`, `touch-sim` (Test der ganzen Kette ohne Finger);
  `cb.py konsole` kann Befehlsfolgen (`a | @2 | b`).

### Schritt 5 – Audio (06.11.2026)

- Audio-Task als einziger Eigentümer von I2S1 und `SD_MODE`; WAV aus LittleFS, Abtastrate aus der Datei,
  20 ms Vorlauf / 30 ms Nachlauf, Verstärker zwischen den Tönen aus.
- WAV-Parser `cb_wav` im Kern, mit Fuzzer getestet; defekte oder fehlende Dateien → stumm, nie Absturz.
- Tonrangfolge Klingeln > Fehler = kein Netz > Erfolg > Tipp; Lautstärkestufen 15–100 %, gekappt auf 40 % digital
  (AU-B-02), im NVS gespeichert, kurzer Druck auf den Boot-Taster schaltet weiter.
- Neue, eigene Töne ohne Grundton unter 880 Hz (`tools/toene/erzeuge_toene.py`), `cb.py toene` flasht sie.
- Reaktionen: innen Klingelton; außen Erfolgs-, Fehler- oder Kein-Netz-Ton (F-4); Türbefehl innen Erfolg/Fehler (F-2).
- Mikrofon-Diagnose `audio-check` und `listen` (Mikrofon nur auf Befehl über USB, sonst aus).

### Schritt 4 – Türbefehl (06.11.2026)

- Challenge–Response in `cb_link`: REQUEST → CHALLENGE (Nonce aus dem Hardware-Zufall, 2 s, einmalig, nur die
  neueste je Wohnung gültig) → CONFIRM → ACK; Antwort vor Aktion; wiederholte Bestätigung bekommt die gespeicherte
  Antwort, öffnet nie zweimal. Kein Zähler im NVS.
- Ratenbegrenzung je Quell-IP vor Warteschlange und HMAC (`cb_ratelimit`, 20 Rahmen Burst, 10/s).
- Außen: Entscheidung mit vorläufiger Sperrzeit 5 s, Öffnen vorerst nur im Log (Puls mit Schritt 7).
- Innen: Konsolenbefehl `door`; Modem-Sleep auf der jeweils wartenden Seite während der Transaktion aus.

### Schritt 3 – Netz (06.11.2026)

- WLAN ereignisgesteuert mit wachsendem Abstand (1 s … 60 s), Ländercode DE, Suche über alle Kanäle,
  Modem-Sleep im Ruhezustand an, beim Klingeln auf der Außeneinheit aus (M-23).
- UDP 4210; Datagramme gehen per Queue an die Hauptschleife, die die Protokoll-Engine allein besitzt.
- Protokoll-Engine `cb_link`: Sitzungen mit Challenge (PING/PONG mit Nonce), 64er-Duplikatfenster, Quittung
  vor Aktion, Quittungen an Sitzung **und** Nummer gebunden, 3 Wiederholungen à 300 ms, 3 Sendeslots,
  Herzschlag 30 s (5 s bis zum ersten Kontakt), drei Ausfälle = nicht erreichbar.
- Adressen: feste IP aus der Provisionierung, sonst gelernt aus authentischen Rahmen, sonst mDNS
  (`clearbell-aussen/-eg/-og.local`); neu bekannte Adresse → sofort pingen.
- Konsole `net`, `ring eg|og [Anzahl]` (mit Messreihe), `sleep`, `wifi-drop`; Status-LED grün/rot/bernstein.

### Schritt 2 – Grundstellung, Modi, Provisionierung (06.11.2026)

- Werkszustand-Partition `fctry` (Rolle, WLAN, Gerätepasswort, Schlüssel, optionale Gegenstellen-IPs), gelesen
  von `cb_provisioning`, geschrieben vom PC (`cb.py provisionieren`, Anlagendatei außerhalb des Repos).
- Rolle passt nicht zum Image oder Daten fehlen → Einrichtungsmodus, sonst nichts.
- Betriebsmodi Normal / Wartung / Einrichtung über den Boot-Taster, Logik auf dem PC getestet.
- Werksreset `factory-reset JA` nur im Einrichtungsmodus.

### Schritt 1 – Gerüst (06.11.2026)

- ESP-IDF-Projekt mit Arduino-ESP32 als Komponente (R21), Versionen fest als Paar: ESP-IDF v5.5.5 ↔
  Arduino-ESP32 3.3.12.
- Ein Image je Einheitentyp (`aussen`, `innen`), Auswahl über Kconfig, Prüfung zur Übersetzungszeit.
- Partitionstabelle mit `fctry` (Werkszustand) und `nvs_keys` (Reserve für Härtungsstufe B).
- Watchdog für Hauptschleife und beide Leerlauf-Tasks, Coredump in den Flash, Rollback-fähiger Bootloader.
- Startsequenz Schritte 1–5 (SA 5.1): Türöffner-Pin LOW schon im statischen Konstruktor, Verstärker stumm, LED
  aus, Log über USB ohne Blockieren, Neustartgrund und Startzähler.
- Konsole mit `info`, `selftest`, `reboot`, `wdt-test`, `crash-test`, `coredump-clear`.
- Kern `cb_core`: Protokoll-v2-Rahmen (Kodieren, Prüfen in der Reihenfolge aus SA 4.2), HMAC-Selbsttest
  RFC 4231; PC-Tests mit eigenem Mini-Testrahmen.

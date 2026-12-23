# ClearBell — Smart-Doorbell (ESP32-S3, Hardware + Firmware)

🇬🇧 [English version](README.en.md)

Selbst entwickeltes Türklingelsystem für ein Zweifamilienhaus — vollständig
eigenentwickelt von der Schaltung über das PCB-Layout bis zur Firmware.
Das Projekt dokumentiert nicht nur *was* gebaut wurde, sondern die
**begründeten Technikentscheidungen** dahinter.

> Leitsatz des Projekts: **„Keep it simple, but working."**

**Aktuelle Generation: V0.2** — Redesign auf den ESP32-S3. Beide Platinen sind fertig
verlegt, bei PCBWay gefertigt und bestückt und in Betrieb genommen. Die erste Generation läuft
im Haus und liegt im [Archiv](archiv/V0.1/).

> ### 🚧 In Arbeit: V0.3 — von 4 auf 2 Lagen
> Beide Platinen sollen künftig mit **2 statt 4 Kupferlagen** auskommen: so wenige Lagen wie möglich, mehr nur mit
> gutem Grund. Der erste Entwurf ist da, die Leiterbahnen hat ein eigenes Programm automatisch verlegt. Er ist noch
> nicht gefertigt und nicht zum Nachbauen gedacht.
>
> 👉 [**Entwurf V0.3: Layout, Vergleich mit V0.2 und offene Punkte**](hardware/V0.3_Entwurf/README.md)

| Außeneinheit V0.2 | Inneneinheit V0.2 |
|---|---|
| ![Außeneinheit V0.2 – KiCad-3D-Ansicht](docs/img/v0.2_aussen_3d.png) | ![Inneneinheit V0.2 – KiCad-3D-Ansicht](docs/img/v0.2_innen_3d.png) |
| 110 × 60 mm, 4 Lagen, 12 V DC | 98 × 60 mm, 4 Lagen, USB-C |

| Außeneinheit V0.3 (Entwurf) | Inneneinheit V0.3 (Entwurf) |
|---|---|
| ![Außeneinheit V0.3 – Entwurf auf 2 Lagen](docs/img/v0.3_aussen_3d.png) | ![Inneneinheit V0.3 – Entwurf auf 2 Lagen](docs/img/v0.3_innen_3d.png) |
| 110 × 60 mm, **2 Lagen**, 12 V DC | 98 × 60 mm, **2 Lagen**, USB-C |

---

## Überblick

Eine **Außeneinheit** an der Haustür und zwei baugleiche **Inneneinheiten**
(je eine pro Wohnung). Klingeln und Türöffnen laufen als quittierte,
gegen Replay abgesicherte Transaktionen über WLAN/UDP.

| Merkmal | V0.2 |
|---|---|
| Controller | ESP32-S3-WROOM-1-N16R8 (16 MB Flash, 8 MB PSRAM), beide Einheiten |
| Stromversorgung außen | 12 V DC (SELV) → 3,3 V mit LMR33630; Polyfuse, TVS-Diode, Verpolschutz |
| Stromversorgung innen | USB-C 5 V → 3,3 V mit TLV62568 |
| Programmierung | natives USB (USB-Serial-JTAG) — innen über die USB-C-Buchse, außen über eine zusätzliche Service-USB-C |
| Bedienung | kapazitive Touch-Taster mit Bronze-Elektroden, ESD-geschützt |
| Audio | MAX98357A I2S-Class-D, Visaton K 50 FL (außen) / K 50 SQ (innen) |
| Mikrofon | Infineon IM72D128V01 (PDM, IP57) auf beiden Einheiten |
| Anzeige | zweifarbige Status-LED (grün / rot, zusammen bernstein) |
| Türöffner | Low-Side-MOSFET mit Freilaufdiode |
| Kommunikation | WLAN + UDP über den Heim-Router, Türbefehl per HMAC-SHA256 authentifiziert |

---

## Was sich gegenüber V0.1 geändert hat — und warum

- **ESP32-S3 statt ESP32.** Natives USB: Flashen und Logs ohne UART-Adapter und ohne
  Tastendruck. PSRAM für Audiopuffer, Flash-Reserve für zwei OTA-Partitionen, vom
  Hersteller zugesagte Verfügbarkeit bis 2033.
- **Mikrofon auf beiden Einheiten** — als Vorbereitung für späteres Wechselsprechen.
  Die Wahl fiel auf ein PDM-Mikrofon, das direkt an 3,3 V läuft: kein zweiter
  Spannungsbereich, keine Pegelwandler.
- **Keine SD-Karte mehr.** Die Klingeltöne sollen im Flash liegen und über die
  Statusseite getauscht werden — ein Steckverbinder und ein mechanischer Fehlerpfad weniger.
- **4 Lagen statt 2** (V0.3 soll [wieder mit 2 auskommen](hardware/V0.3_Entwurf/README.md)). Beide Innenlagen sind Masse; jede Signallage hat ihre Bezugsfläche direkt
  darunter. Grund: Bei 1,6 mm liegt der dicke Kern zwangsläufig zwischen den Innenlagen, eine
  eigene Versorgungslage brächte dort kaum Flächenkapazität. Bekannte Abweichung (Inneneinheit):
  Eine 3,3-V-Leitung verläuft auf In2 und unterbricht dort die Massefläche.
  USB D+/D−, I2S_BCLK, I2S_WS und LED_RED auf der Unterseite kreuzen diesen Schlitz; ihr Rückstrom
  muss ausweichen. Funktional unkritisch bei USB Full Speed, aus EMV-Sicht aber vermeidbar.
  In V0.3 entfallen die Innenlagen und damit dieser Schlitz; dort darf die Massefläche unter schnellen
  Signalen höchstens 1,6 mm unterbrochen sein.
- **Vias neben den Pads, nicht darin.** Ein Via im Pad zieht beim Reflow Lot ab. Der DRC
  prüft das nicht — deshalb eigene Prüfskripte über alle Vias und Pads.
- **Touch ohne Shield/Guard.** Die Bronze-Elektroden bleiben frei zugänglich. Gegen Drift
  durch Feuchte ist eine adaptive Baseline in der Firmware vorgesehen; die ESD-Dioden haben
  nur 0,5 pF, damit die Empfindlichkeit erhalten bleibt.
- **Türöffner-Freilaufdiode auf 1 A ausgelegt** (SMA-Gehäuse). In V0.1 saß dort eine
  Signaldiode, die für den Spulenstrom des Türöffners zu klein war.

Der Funk-Transport bleibt WLAN/UDP über den Router — ESP-NOW wurde an den echten
Montageorten gemessen und verworfen, siehe
[`docs/Funkvalidierung_ESPNOW.md`](docs/Funkvalidierung_ESPNOW.md).

---

## Repo-Struktur

```
clearbell/
├── hardware/                  KiCad 10; V0.2 gefertigt, V0.3 im Entwurf
│   ├── Ausseneinheit/         Schaltplan, Platine, Schaltplan.pdf
│   │   └── fertigung/         Gerber-ZIP, Stückliste, Bestückungsdaten
│   ├── Inneneinheit/          dito
│   └── V0.3_Entwurf/          V0.3 auf 2 Lagen: Layout, Stand, offene Punkte (DE/EN)
├── firmware/                  V0.2-Firmware (ESP-IDF), Werkzeuge, Testprotokoll
├── docs/
│   ├── img/                   3D-Ansichten V0.2 und V0.3, Kupferbilder V0.3
│   ├── pcbway-review/         Bewertung der PCBWay-Platinen mit Fotos (DE/EN)
│   ├── Softwarearchitektur_V0.2.md      Firmware-Architektur, Laufzeit, Sicherheit
│   ├── Softwarearchitektur_V0.2.en.md   dasselbe auf Englisch
│   └── Funkvalidierung_ESPNOW.md
└── archiv/V0.1/               erste Generation: Hardware, Firmware, Dashboard, Dokumentation
```

---

## Fertigung

Angaben zur gefertigten Generation V0.2:

| | |
|---|---|
| Lagenaufbau | 4 Lagen, 1,6 mm, FR-4 (S1000H, TG150), 1 oz außen und innen, keine Impedanzkontrolle |
| Oberfläche | HAL bleifrei, Lötstopplack grün, Bestückungsdruck weiß (nur oben) |
| Bestückung | einseitig, maschinell — außen 56, innen 33 Bauteile |
| Stückliste | je Einheit in `fertigung/`, mit Spalte „Ersatz zulässig" (kritische Teile ohne Ersatz) |
| Prüfung | DRC und ERC ohne Befund |

### Erfahrung mit PCBWay

Leiterplatten und Bestückung der V0.2 hat **[PCBWay](https://www.pcbway.com)** übernommen. Die Leiterplatten
wurden im Rahmen eines Sponsorings gefertigt, Bestückung und Bauteile habe ich selbst bezahlt.

Mein Fazit als Leiterplattenentwickler, der beruflich fast täglich Platinen in der Hand hat:

- **Leiterplatten sehr gut:** Lötstopp und Bestückungsdruck sauber und passgenau, HAL-Oberfläche gleichmäßig, keine Delamination,
  Platinen plan und gratfrei.
- **Bestückung sehr gut:** alle Bauteile lagerichtig, kritische Stellen (USB-C, QFN-Audioverstärker, ESP32-S3-Modul)
  ohne Brücken verlötet.
- **Auf Anhieb funktionsfähig:** Inbetriebnahme und 24-Stunden-Dauertest ohne einen einzigen Fertigungsfehler.
- **Kommunikation sehr gut:** fachlich sinnvolle Rückfragen zur Stückliste, Auftragsfortschritt auf der Website
  Schritt für Schritt nachvollziehbar.

Ich würde PCBWay wieder beauftragen.

📋 [**Ausführliche Bewertung mit Fotos**](docs/pcbway-review/README.md) · 🇬🇧 [English version](docs/pcbway-review/README.en.md)

---

## Firmware

Die **V0.2-Firmware** liegt unter [`firmware/`](firmware/README.md): ein ESP-IDF-Projekt (v5.5.5) mit dem
Arduino-Core als Komponente, ein Image für außen und eins für innen. Sie ist portiert, auf allen drei Boards
getestet und am 12.11.2026 abgenommen. Enthalten sind unter anderem ein authentifiziertes Protokoll mit Sitzungen,
Türbefehl per Challenge–Response, Touch mit adaptiver Baseline, Statusseite mit Gerätepasswort, Fern-Öffnen per
Push aufs Handy, Einrichtung ohne PC über ein eigenes WLAN und signierte Updates mit Rückfall. Den Stand jedes
Schritts und die Belege zeigen das [Firmware-README](firmware/README.md) und das
[Testprotokoll](firmware/docs/Testprotokoll.md). Offen sind noch der 72-h-Dauertest und einige Handprüfungen.

Die Firmware der ersten Generation (Arduino, quittiertes UDP-Protokoll, HMAC-gesicherter Türbefehl, eigener
WAV-Player) läuft weiter im Haus und liegt unter [`archiv/V0.1/firmware/`](archiv/V0.1/firmware/).

**Wie die V0.2-Firmware aufgebaut ist und warum, beschreibt ein eigenes Dokument:** Architektur und
Ausführungsmodell, authentifiziertes Protokoll, Startsequenz und Laufzeitverhalten,
Datenhaltung und Flash-Aufteilung, ein Sicherheitskapitel mit Angreifermodell,
**offen benannten Restrisiken** und einem Abgleich mit ETSI EN 303 645, Fehlerverhalten,
Portierungsplan und Teststrategie. Die aktuelle Revision 2 ist das Ergebnis eines
kritischen Reviews der ersten Fassung mit 29 Befunden.

📄 [**Softwarearchitektur V0.2**](docs/Softwarearchitektur_V0.2.md) · 🇬🇧 [English version](docs/Softwarearchitektur_V0.2.en.md)

Was dort bereits läuft und was noch Entwurf ist, ist durchgehend gekennzeichnet — ebenso die
fünf Verhaltensfragen, die bewusst noch offen sind.

---

## Stand

- **V0.3 (Entwurf, 23.12.2026):** Beide Platinen sind automatisch auf 2 Lagen verlegt, ohne offene Verbindung und
  ohne Fehler in der KiCad-Prüfung. Außen ist das Layout die Grundlage für die weitere Arbeit, innen ein erstes Versuchsergebnis.
  Vor einer Fertigung sind noch [mehrere Punkte offen](hardware/V0.3_Entwurf/README.md#was-vor-einer-fertigung-noch-offen-ist).
- **V0.2:** Platinen am 24.10.2026 von PCBWay geliefert, Leiterplatten und Bestückung ohne Mangel
  ([Bewertung](docs/pcbway-review/README.md)). Inbetriebnahme beider Einheiten bestanden (Versorgung, USB/Flash,
  Audio, Mikrofon, Touch, Türausgang, WLAN). Die neue [Firmware](firmware/README.md) ist portiert und am
  12.11.2026 abgenommen; alle drei Boards (eine Außen-, zwei Inneneinheiten) liefen 24 Stunden ohne Neustart
  und ohne fehlgeschlagenes Klingeln. Derzeit läuft die Härtung (verschlüsselter Schlüsselspeicher, Sicherheitstests).
  Der Test mit dem echten Türöffner ist bestanden, die Statusseite läuft auf allen drei Boards über HTTPS. Noch offen:
  Prüfung der HTTPS-Seite am Handy sowie Funktest und 72-h-Dauertest am Montageort, sobald die Gehäuse gebaut sind.
  Zwei bei der Inbetriebnahme gemessene Schwächen der 5-V-Versorgung (B-18, B-19) stehen auf der
  [V0.3-Seite](hardware/V0.3_Entwurf/README.md#was-vor-einer-fertigung-noch-offen-ist); wer V0.2 nachbaut, sollte sie kennen.
- **V0.1:** läuft im Haus; WLAN/UDP-Transport im Dauertest ohne Paketverlust.

---

## Hinweise

- **Datenblätter** der verwendeten Bauteile sind aus Urheberrechtsgründen **nicht** enthalten —
  sie sind über die Herstellerseiten frei verfügbar; die Typen stehen in den Stücklisten.
- Die eigene KiCad-Bibliothek ist in Schaltplan und Platine eingebettet. Die meisten
  **3D-Modelle** stammen aus der KiCad-Standardbibliothek und erscheinen in jeder
  KiCad-10-Installation; zehn Bauteile nutzen Herstellermodelle (Littelfuse, Panasonic,
  Infineon, TI, WAGO), die aus Lizenzgründen nicht enthalten sind — dort zeigt die
  3D-Ansicht nur die Pads.
- Netzwerknamen, Passwörter und kryptografische Schlüssel sind nicht im Repo.
- **Sicherheitslücken** bitte vertraulich melden, nicht als Issue — wie, steht in
  [`SECURITY.md`](SECURITY.md).

## Lizenz

[MIT](LICENSE) © 2026 André Körner

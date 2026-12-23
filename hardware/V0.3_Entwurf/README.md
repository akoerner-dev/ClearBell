# ClearBell V0.3 — Entwurf: von 4 auf 2 Lagen

🇬🇧 [English version](README.en.md) · ⬅️ [Zur Projektübersicht](../../README.md)

> 🚧 **Arbeitsstand vom 23.12.2026, nicht zum Nachbauen.** Nichts davon ist gefertigt oder zur Fertigung
> freigegeben, Fertigungsdaten gibt es deshalb noch nicht. Gefertigt, geprüft und in Betrieb genommen ist
> **V0.2** ([`Ausseneinheit/`](../Ausseneinheit/), [`Inneneinheit/`](../Inneneinheit/)).

**Ziel von V0.3:** Beide Platinen sollen mit **2 statt 4 Kupferlagen** auskommen, also mit Leiterbahnen nur auf Ober-
und Unterseite. Dahinter steht der Grundsatz: so wenige Lagen wie möglich, mehr nur mit gutem Grund. Die Leiterbahnen in
diesem Ordner hat ein Programm verlegt, nicht ein Mensch.

| Außeneinheit, 2 Lagen | Inneneinheit, 2 Lagen |
|---|---|
| ![Außeneinheit V0.3, Oberseite](../../docs/img/v0.3_aussen_3d.png) | ![Inneneinheit V0.3, Oberseite](../../docs/img/v0.3_innen_3d.png) |
| ![Außeneinheit V0.3, Unterseite](../../docs/img/v0.3_aussen_3d_unten.png) | ![Inneneinheit V0.3, Unterseite](../../docs/img/v0.3_innen_3d_unten.png) |

---

## Stand

| | Außeneinheit | Inneneinheit |
|---|---|---|
| Status | Grundlage für die weitere Arbeit | erstes Versuchsergebnis, wird noch überarbeitet |
| Schaltplan | V0.2 mit Änderungen (siehe unten) | unverändert V0.2 |
| Platzierung | 8 Bauteile versetzt, 28 Testpunkte entfernt | unverändert V0.2 |
| KiCad-Prüfung der Platine (DRC) | 0 Fehler, 0 offene Verbindungen, 3 Warnungen zum Bestückungsdruck am Rand (1 davon bewusst zugelassen) | 0 Fehler, 0 offene Verbindungen, 1 bewusst zugelassene Warnung zum Bestückungsdruck am Rand |
| KiCad-Prüfung des Schaltplans (ERC) | 0 Fehler, 3 Warnungen | 0 Fehler, 1 Warnung |
| Platine passt zum Schaltplan | ja | ja |

Der Vergleich mit den gefertigten Platinen:

| | Außen V0.2 | Außen V0.3 | Innen V0.2 | Innen V0.3 |
|---|---:|---:|---:|---:|
| Kupferlagen | 4 | **2** | 4 | **2** |
| Dicke | 1,6 mm | 1,0 mm | 1,6 mm | noch offen |
| Durchkontaktierungen (Vias) | 400 | 80 | 360 | 73 |
| davon Masse | 350 | 45 | 331 | 48 |
| Länge aller Leiterbahnen | 1288 mm | 924 mm | 525 mm | 533 mm |

In den Kupferbildern ist die Unterseite von oben durch die Platine gesehen, in den 3D-Ansichten oben direkt von unten.

**Außeneinheit**

![Kupferlagen der Außeneinheit V0.3](../../docs/img/v0.3_aussen_kupfer.png)

**Inneneinheit**

![Kupferlagen der Inneneinheit V0.3](../../docs/img/v0.3_innen_kupfer.png)

---

## Wie das Layout entstanden ist

Die Bahnen verlegt **boardkit**, eine eigene Python-Werkzeugkette für KiCad (noch nicht öffentlich). Sie plant alle
Verbindungen gemeinsam, arbeitet nur auf einer Kopie und lässt jedes Ergebnis von KiCad selbst prüfen.

- **Masse zuerst.** Bei 2 Lagen fehlen die beiden Masselagen aus V0.2. Deshalb bleibt die Unterseite möglichst
  geschlossen, und unter schnellen Signalen (USB, I2S-Takte, Mikrofon) darf die Massefläche höchstens 1,6 mm
  unterbrochen sein.
- **Platzierung außen geändert.** Mikrofon rechts vom Controller, Verstärker und Lautsprecheranschluss links davon.
  Erst damit gelangen alle Verbindungen auf 2 Lagen. Die Pinbelegung des Controllers ist unverändert, die Firmware
  braucht dafür keine Anpassung.
- **Noch nicht robust.** Verschiebt man dieselbe Platine nur um wenige Hundertstel Millimeter, bleibt meist eine
  USB-Verbindung offen: Von 16 verschobenen Positionen gelangen 5 vollständig. An der Hälfte davon wurde das Programm
  verbessert; an den acht Positionen, die es noch nicht kannte, gelang es nur einmal. Ziel ist ein Verleger, der auch nach
  Layoutänderungen und auf anderen Platinen zuverlässig arbeitet.

---

## Was in V0.3 schon entschieden ist

Die Kennungen (B-xx) stammen aus der internen Sammelliste für V0.3.

Begriffe: *Masse* ist der gemeinsame Bezugspunkt aller Signale, meist eine große Kupferfläche. Ein *Via* verbindet Ober-
und Unterseite. *VBUS* ist die 5-V-Leitung von USB, *I2S* die digitale Tonverbindung zum Verstärker.

| Punkt | Außen | Innen |
|---|---|---|
| **B-26_Zwei_Lagen:** 2 statt 4 Kupferlagen | im Entwurf | als erstes Ergebnis im Entwurf |
| **B-27_Keine_Testpunkte:** keine fest eingeplanten Testpunkte mehr | umgesetzt | offen |
| **B-24_USB_Testpunkte:** keine Testpunkte an D+/D− | umgesetzt | offen |
| **B-23_Bodenpad_Verstaerker:** Bodenpad des MAX98357A mit einem Via an die Masse der Unterseite | umgesetzt | offen: V0.2 hat dort eins, der Verleger hat keins gesetzt |
| **LED-Vorwiderstände** 1 kΩ statt 750 Ω, ein Bauteilwert weniger | umgesetzt | offen |
| **Kondensatoren:** besser lieferbare Typen, unter anderem für 100 nF | offen (Stückliste) | offen (Stückliste) |
| **B-17_Masseschlitz_innen:** Die 3,3-V-Leitung, die in V0.2 die innere Masselage unterbricht, entfällt mit den Innenlagen | — | im Entwurf |
| **B-16_Tueroeffner_Ort:** Die Ansteuerung bleibt auf der Außenplatine, der Schutz kommt aus der Montage des Gehäuses | entschieden am 22.12.2026 | — |

---

## Was vor einer Fertigung noch offen ist

**Layout**

| Punkt | Worum es geht |
|---|---|
| I2S-Datenleitung | `I2S_DOUT` steht noch nicht auf der Liste der schnellen Signale. Die Massefläche auf der Gegenseite ist entlang der Bahn außen auf 2,1 mm und innen auf 4,1 mm unterbrochen; das nächste Masse-Via am Lagenwechsel liegt 5,4 mm bzw. 4,0 mm entfernt. |
| Bereiche ohne Massefläche | Auf der Oberseite fehlt die Massefläche außen an drei Stellen (122, 18 und 10 mm²) und innen an einer (grob 15 mm²). |
| Eingangskondensator innen | C_IN1 sitzt wie in V0.2 am falschen Ende des Spannungsreglers, 2,9 mm vom Versorgungspin; empfohlen ist direkt daneben. |
| **B-29_Reglermasse_innen** | Der Massepin des Spannungsreglers, C_IN1 und C_OUT1 liegen auf der Oberseite auf drei getrennten Masseflächen und sind nur über Vias und die Unterseite verbunden. In V0.2 lagen sie auf einer Fläche. Das kann mehr Störungen und Wärme bedeuten; die Verbindung soll direkt auf der Oberseite laufen. |
| **B-28_Waermefallen** | Masseanbindung kleiner Bauteile so ändern, dass sie beim Löten gleichmäßig warm werden; betrifft außen CinX1, CoutX1 und Cvcc1. |
| Mikrofon-Kondensator außen | C_MIC1 sitzt weiter vom Mikrofon entfernt als empfohlen. |
| **B-20_Befestigung_aussen** | Es gibt wie in V0.2 zwei 5-mm-Löcher. Lage, Größe und Anzahl müssen noch zum Gehäuse passen. |
| **B-21_Befestigung_innen** | Passen die zwei vorhandenen M3-Löcher zum Gehäuse, sitzt die USB-C-Buchse bündig? |
| Lagenaufbau innen | Die Datei der Inneneinheit nennt noch Schichten und Dicke von V0.2; verlegt sind 2 Lagen. |

**Schaltung**

| Punkt | Worum es geht |
|---|---|
| **B-18_VBUS_Rueckstrom** (außen) | An V0.2 gemessen: An der offenen Service-USB-Buchse liegen 0,97 V statt unter 0,2 V. Abhilfe: kleinerer Entladewiderstand oder Diode mit weniger Sperrstrom. |
| **B-19_VBUS_Ueberschwingen** (innen) | An V0.2 gemessen: Beim Einstecken schwingt die 5-V-Versorgung auf mindestens etwa 5,9 V über, der Regler verträgt höchstens 6 V. Abhilfe: Dämpfung am Eingang oder ein Regler mit mehr Reserve. |
| **B-25_Signalangaben** | Takt, Flankenzeit und Strom je Netz im Schaltplan angeben, damit das Werkzeug störende Signale zuerst verlegt. |
| Texte im Schaltplan | Der Hinweis zum LED-Strom rechnet außen noch mit 750 Ω, der Rahmen „TESTPOINTS“ ist dort leer. |

**Bauteile und Fertigung**

| Punkt | Worum es geht |
|---|---|
| **B-13_Beschaffbarkeit** | Pflicht vor jeder Fertigung: für jedes Bauteil zwei Bezugsquellen mit ausreichendem Lagerbestand. |
| **B-12/B-14_Kosten** | Alle Baugruppen auf Kosten durchsehen, zum Beispiel Stromversorgung außen, Mikrofon innen, Klemmen. |
| Stückliste | Für V0.3 gibt es noch keine. |
| Material und Dicke | 2 Lagen mit 1,0 mm beim Fertiger klären, ebenso den Halt der USB-Buchse bei 1,0 mm und ob das Via im Bodenpad verschlossen wird. |
| Zugang zu Bootpins und serieller Schnittstelle | Ohne Testpunkte bleiben außen USB und die beiden Taster. Prüfen, ob das für die Inbetriebnahme reicht. |

**Erst an einer gefertigten Platine belegbar:** Störabstrahlung, Erwärmung, USB-Verbindung und Mikrofonqualität auf
2 Lagen.

---

## Ideen für später

Gesammelt, aber für V0.3 nicht zugesagt:

- **B-01_ESP32-S31** statt ESP32-S3, frühestens 2027 neu prüfen
- **B-02_MAX98365** als möglicher Nachfolger des Verstärkers
- **B-03_Gegensprechen**, zunächst als Wechselsprechen; Mikrofone sind auf beiden Einheiten vorhanden
- **B-04_Sprachfunktion** mit Erkennung auf einem eigenen Rechner im Haus
- **B-05_Touch_Schirmung**, falls die Tasten bei Feuchte driften
- **B-06_Kamera**, **B-07_Batteriebetrieb**, **B-08_Cloud_Anbindung**
- **B-15_Fern-Oeffnen_iOS**; heute läuft es über eine Android-App
- **B-22_Rueckmeldung_Klingeln:** eigener Ton, wenn die Inneneinheit nicht antwortet, der Bewohner aber per Handy
  benachrichtigt wurde
- **B-09_Verkauf** ist nicht geplant; er würde unter anderem CE- und Funkzulassung voraussetzen

Verworfen: **B-10_Verstaerker_an_5V** (die Lautstärke reicht) und **B-11_Tasterbeleuchtung**.

---

## Dateien

```
V0.3_Entwurf/
├── Ausseneinheit/   ClearBell_V0.3_Aussen (.kicad_pro, .kicad_sch, .kicad_pcb, .kicad_dru), Schaltplan.pdf
└── Inneneinheit/    ClearBell_V0.3_Innen  (dito)
```

KiCad 10. Zu 3D-Modellen und Bibliotheken gelten die [Hinweise auf der Startseite](../../README.md#hinweise).

# pixoo.library

Eine Shared Library für AmigaOS 3.x, die ein **Divoom Pixoo 64** (auch Pixoo 16/32) über das
Netzwerk ansteuert, dazu das Shell-Programm **PixooCtl**. Vorbild ist die Python-Bibliothek
[pixoo](https://pypi.org/project/pixoo/).

## Funktionen

- Display an/aus, Helligkeit, Kanal, Zifferblatt
- Uhr des Geräts nach der Amiga-Uhr stellen (Zeitzone aus den Locale-Einstellungen), 12/24-Stunden-Anzeige
- Summer des Geräts ertönen lassen
- Werkzeuge des Geräts: Countdown, Stoppuhr, Anzeigetafel, Lautstärkemesser
- Geräteeinstellungen auslesen (`Channel/GetAllConf`)
- Beliebige JSON-Befehle senden und die Antwort erhalten
- 64×64-Framebuffer (16/32 ebenfalls) mit Pixeln, Linien, Rechtecken, Text und direktem
  Pufferzugriff; `PixooPush()` zeigt ihn an
- Eingebauter proportionaler Pixelfont (5 px, Umlaute, gleich breite Ziffern für Uhren)
- Beliebige Amiga-Bitmap-Fonts (`OpenDiskFont()`) für Text im Framebuffer
- Lauftext, den das Gerät selbst darstellt
- Bilder in jedem Format, das das Datatypes-System liest (IFF, PNG, JPEG …), passend
  skaliert mit festem Seitenverhältnis; Transparenz wird über den Hintergrund geblendet
- GIF-Animationen (von der Library dekodiert, bis 59 Bilder), vom Gerät abgespielt
- PixooCtl: Diashow aller Bilder einer Schublade
- Amiga-Bildschirm (oder einen Ausschnitt) auf dem Display spiegeln, auch HAM, EHB und Grafikkarten-Bildschirme
- Läuft mit jedem TCP/IP-Stack mit bsdsocket.library (Roadshow, AmiTCP, Miami). Nur HTTP,
  daher keine SSL-Bibliothek nötig.
- Timeouts; Ctrl-C bricht Netzwerkzugriffe ab

## Voraussetzungen

- AmigaOS 3.0 oder neuer (entwickelt für 3.2), 68000 oder besser
- für Bilder außer GIF: picture.datatype V43 oder neuer (ab AmigaOS 3.5)
- ein laufender TCP/IP-Stack
- ein Pixoo 64 im selben Netz

## PixooCtl

```
PixooCtl HOST/A,PORT/K/N,TIMEOUT/K/N,SIZE/K/N,ON/S,OFF/S,BRIGHTNESS=BRI/K/N,
         CHANNEL/K/N,CLOCK/K/N,FONT/K,FILL/K,TEST/S,CHARSET/S,TEXT/K,X/K/N,Y/K/N,
         COLOR/K,TIME/S,CLEARTEXT/S,SCROLL/K,TEXTID/K/N,DEVFONT/K/N,WIDTH/K/N,
         SPEED/K/N,DIR/K,ALIGN/K,DEMO/K/N,CMD/K,GET/K,INFO/S,IMAGE/K,ANIM/K,
         ENLARGE/S,DELAY/K/N,FRAMES/K/N,SHOW/K,PATTERN/K,SECONDS/K/N,REPEAT/S,
         RANDOM/S,SETTIME/S,ZONE/K,HOURS/K/N,BUZZER/K,
         TIMER/K,STOPWATCH/K,SCORE/K,NOISE/K,MIRROR/K,REGION/K
```

| Option | Bedeutung |
|---|---|
| `HOST` | IP-Adresse oder Name des Pixoo |
| `ON` / `OFF` | Display an/aus |
| `BRIGHTNESS=n` | Helligkeit 0–100 |
| `CHANNEL=n` | 0 Zifferblätter, 1 Cloud, 2 Visualizer, 3 eigene Seiten |
| `CLOCK=n` | Nummer des Zifferblatts |
| `SETTIME` | Uhr des Geräts nach Uhrzeit und Zeitzone des Amiga stellen |
| `ZONE=+h[:mm]` | Zeitzone für `SETTIME` in Stunden östlich von UTC, z. B. `+1`, `-5`, `+5:30` (Vorgabe: Locale-Einstellungen) |
| `BUZZER=ms[/an/aus]` | Summer: ein Ton von `ms`, oder Töne von `an` ms mit `aus` ms Pause, insgesamt `ms` (höchstens 60000) |
| `TIMER=m:ss` | Countdown starten (auch nur Sekunden, oder `STOP`) |
| `STOPWATCH=x` | Stoppuhr: `START`, `STOP` oder `RESET` |
| `SCORE=blau:rot` | Anzeigetafel zeigen, Punkte 0–999 |
| `NOISE=ON` | Lautstärkemesser an (`ON`) oder aus (`OFF`); der getestete Pixoo 64 stürzt bei einem danach gesendeten Bild ab |
| `MIRROR=schirm` | öffentlichen Bildschirm spiegeln bis Ctrl-C (`FRONT`: der vorderste öffentliche); gesendet wird nur bei Änderungen, `DELAY` = mindestens ms pro Bild, `FILL` = Hintergrund |
| `REGION=x,y,b,h` | Ausschnitt des Bildschirms für `MIRROR` |
| `HOURS=n` | Stundenanzeige der Zifferblätter, 12 oder 24 (vergisst das Gerät beim Ausschalten) |
| `FILL=RRGGBB` | Display mit einer Farbe füllen |
| `TEST` | Testbild anzeigen |
| `FONT=name/größe` | Amiga-Font für `TEXT`, `TIME` und `CHARSET`, z. B. `FONT=SevenAlone/7` |
| `CHARSET` | alle Zeichen des aktuellen Fonts anzeigen |
| `IMAGE=datei` | Bild zeichnen, auf Displaygröße verkleinert |
| `ANIM=datei` | GIF-Animation abspielen; über dem, was `FILL`, `TEST`, `IMAGE`, `TEXT` … gezeichnet haben |
| `ENLARGE` | kleine Bilder auch auf Displaygröße vergrößern |
| `DELAY=n` | Millisekunden pro Bild von `ANIM` (Vorgabe: Mittelwert der Datei) |
| `FRAMES=n` | höchstens so viele Bilder von `ANIM` senden, 1–59 (Vorgabe 59; längere Animationen werden ausgedünnt) |
| `SHOW=schublade` | Diashow der Bilder einer Schublade, nach Namen sortiert; Ctrl-C beendet sie |
| `PATTERN=muster` | Dateien für `SHOW`, z. B. `#?.(iff\|png)` (Vorgabe alle; Icons werden übergangen) |
| `SECONDS=n` | Anzeigedauer pro Bild bei `SHOW` (Vorgabe 10) |
| `REPEAT` | `SHOW` nach dem letzten Bild wieder von vorn beginnen |
| `RANDOM` | Bilder von `SHOW` in zufälliger Reihenfolge zeigen (jede Runde neu gemischt) |
| `TEXT=text` | Text an `X`,`Y` (Vorgabe 1,1) in `COLOR` zeichnen; `*n` beginnt eine neue Zeile |
| `TIME` | aktuelle Uhrzeit (HH:MM) zentriert in `COLOR` anzeigen |
| `SCROLL=text` | Lauftext, vom Gerät gezeichnet, an `X`,`Y` (Vorgabe 0,28) in `COLOR`, über dem zuletzt gesendeten Bild; das vorher mit `FILL`, `TEST` oder `TEXT` setzen (ein neues Bild entfernt alle Lauftexte) |
| `TEXTID=n` | Nummer des Lauftexts, 0–19 (Vorgabe 0); eine andere Nummer fügt einen zweiten Text hinzu |
| `DEVFONT=n` | Font des Geräts für `SCROLL`, 0–7 (Vorgabe 0); Amiga-Fonts sind hier nicht möglich |
| `WIDTH=n` | Breite des Laufbereichs, 16–64 (Vorgabe 64) |
| `SPEED=n` | Millisekunden pro Schritt, 0–100 (Vorgabe 100; kleiner ist schneller) |
| `DIR=LEFT\|RIGHT` | Laufrichtung (Vorgabe LEFT; von der getesteten Pixoo-64-Firmware ignoriert) |
| `ALIGN=LEFT\|CENTER\|RIGHT` | Ausrichtung im Textbereich (Vorgabe LEFT) |
| `CLEARTEXT` | Lauftexte des Geräts entfernen |
| `X=n`, `Y=n`, `COLOR=RRGGBB` | Position und Farbe für `TEXT` und `SCROLL` (Vorgabe FFFFFF) |
| `DEMO=n` | springendes Quadrat für n Bilder, gibt Bilder/s aus |
| `CMD=json` | JSON-Befehl senden und Antwort ausgeben |
| `GET=key` | eine Einstellung ausgeben, z. B. `GET=Brightness` |
| `INFO` | alle Einstellungen und die Uhrzeit des Geräts ausgeben |
| `PORT`, `TIMEOUT`, `SIZE` | Port (80), Timeout in s (5), Displaygröße (64) |

`FILL`, `TEST`, `CHARSET`, `IMAGE`, `TEXT` und `TIME` zeichnen übereinander; das Ergebnis wird
am Ende einmal gesendet (oder dient `ANIM` und `SHOW` als Hintergrund).

Beispiele: `PixooCtl 192.168.1.50 BRIGHTNESS=40 TEST`,
`PixooCtl 192.168.1.50 FILL=000040 TEXT="Hallo*nAmiga" COLOR=FFFF00`,
`PixooCtl 192.168.1.50 FONT=topaz/8 TIME COLOR=00FF00`,
`PixooCtl 192.168.1.50 IMAGE=Boing.iff TEXT=Boing!`,
`PixooCtl 192.168.1.50 FILL=000000 ANIM=katze.gif FRAMES=20`,
`PixooCtl 192.168.1.50 SHOW=Work:Bilder PATTERN=#?.iff SECONDS=20 REPEAT`

## Demo

Die Schublade `demo` enthält ein Shell-Skript, das die wichtigsten Funktionen von PixooCtl
nacheinander vorführt, dazu einige Bilder (ein springender Ball, Copper-Balken, eine
Diskette, für dieses Projekt gezeichnet). Gestartet wird es in seiner Schublade mit der
Adresse des Pixoo:

```
CD demo
Execute PixooDemo 192.168.1.50
```

## Bauen

Cross-Build mit [bebbos amiga-gcc](https://github.com/bebbo/amiga-gcc) unter `/opt/amiga`:

```sh
git submodule update --init
make            # bin/pixoo.library, bin/PixooCtl, bin/demo
make check      # Host-Test gegen einen Mock-Pixoo (Python 3)
make docs       # API-Referenz mit Doxygen
make guide      # AmigaGuide-Referenz build/pixoo.library.guide
make dist       # Aminet-Archiv dist/PixooLib.lha (braucht doxygen und lha)
```

Die Schnittstelle ist in `include/libraries/pixoo.h` und `include/clib/pixoo_protos.h`
dokumentiert.

## Lizenz

MIT, siehe `LICENSE`. Die HTTP-Schnittstelle des Pixoo ist nicht offiziell dokumentiert; das
Projekt steht in keiner Verbindung zu Divoom.

Die Workbench-Icons des Aminet-Archivs stammen von [Martin „Mason“ Merz](http://masonicons.info/) und werden mit seiner
freundlichen Genehmigung verwendet.

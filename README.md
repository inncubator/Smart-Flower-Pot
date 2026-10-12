# Smart-Flower-Pot

Du hast einen intelligenten Blumentopf entwickelt, der den Bodenfeuchtezustand überwacht und dir dabei hilft, deine Pflanzen automatisch und zuverlässig zu bewässern. Dieses Projekt kombiniert Hardware, Sensorik und Firmware in einer einfach nachvollziehbaren C/C++-Architektur.

## Überblick

Mit dem Smart-Flower-Pot kannst du:
- die Bodenfeuchtigkeit messen
- den Wasserbedarf automatisch erkennen
- eine Pumpe oder ein Ventil steuern
- den Status über die Konsole, eine Weboberfläche oder ein Display überwachen

Das Projekt ist ideal für DIY-Projekte, Prototypen und Lernprojekte rund um IoT, Embedded Systems und Automatisierung.

## Funktionen

- automatische Bewässerung basierend auf Bodenfeuchtigkeit
- Messung von Temperatur und Luftfeuchtigkeit (optional)
- einstellbare Schwellenwerte für die Bewässerung
- einfache Erweiterbarkeit für zusätzliche Sensoren
- energieeffiziente Betriebsmodi, falls dein Board sie unterstützt
- einfaches Anpassen an unterschiedliche Hardware- und Sensor-Konfigurationen

## Benötigte Hardware

Je nach Aufbau brauchst du typischerweise:
- Mikrocontroller-Board (z. B. ESP32, ESP8266, Arduino oder ähnliches)
- Bodenfeuchtesensor
- Temperatursensor oder Luftfeuchtesensor
- Wasserpumpe oder Magnetventil
- MOSFET, Relais oder geeigneten Treiber für die Pumpe
- Stromversorgung
- Verkabelung, Steckbrett oder PCB
- optional: OLED-Display, LEDs, Taster oder Bluetooth-/WLAN-Interface

> Hinweis: Achte darauf, dass du die Pumpe nicht direkt am Mikrocontroller anschließt. Nutze immer passende Treiber und Schutzschaltungen.

## Aufbau und Software

Das Projekt ist in C und C++ geschrieben, was der technischen Ausrichtung des Projekts entspricht. Du findest hier:
- Firmware-Quellcode
- Konfigurationen
- Hardware-bezogene Logik
- optional Beispielskripte oder Build-Dateien

Die genaue Struktur hängt davon ab, wie du das Projekt in deinem Repository organisiert hast. Wenn du die Firmware für ein bestimmtes Board entwickelst, solltest du auch die passende Toolchain und Board-Umgebung berücksichtigen.

## Voraussetzungen

Bevor du loslegst, solltest du eine passende Entwicklungsumgebung installiert haben, zum Beispiel:
- PlatformIO
- Arduino IDE
- GCC/Clang für lokale Builds
- passende Board-Pakete für dein Mikrocontroller-Board

## Einrichtung

1. Klone das Repository:
   ```bash
   git clone https://github.com/inncubator/Smart-Flower-Pot.git
   cd Smart-Flower-Pot
   ```

2. Öffne das Projekt in deiner IDE oder Entwicklungsumgebung.

3. Wähle das passende Board und den richtigen Port aus.

4. Passe die Konfigurationswerte an deinen Sensor und deine Hardware an.

5. Baue das Projekt und lade die Firmware auf dein Board hoch.

## Konfiguration

Du kannst die Funktionalität des Projekts an deine Umgebung anpassen, zum Beispiel über:
- eine Konfigurationsdatei
- ein `config.h`-File
- Build-Parameter
- GPIO-Definitionen
- Sensor-Schwellenwerte

Typische Einstellungen sind:
- Bodenfeuchte-Schwellwert
- Bewässerungsdauer
- Messintervall
- Sensor-Offsets oder Kalibrierung
- Pumpen-Prioritäten oder Timing-Parameter

Ein Beispiel:

```c
#define MOISTURE_THRESHOLD  450
#define PUMP_DURATION_MS    5000
#define MEASURE_INTERVAL_S  600
```

Passe diese Werte an deine tatsächlichen Messwerte und deinen Hardware-Aufbau an.

## Anschlüsse und Pinbelegung

Je nach Hardware-Setup wirst du verschiedene Pins für die Sensoren und die Pumpe verwenden. Typische Beispiele:

- Feuchtesensor -> ADC-Eingang
- Pumpensteuerung -> GPIO über MOSFET oder Relais
- Temperatursensor -> Digitaler GPIO
- LEDs oder Display -> zusätzliche GPIOs

Achte darauf, dass du:
- die richtige Spannung verwendest
- Pins nach Board-Spezifikation belegst
- deine Signale gegen Überspannung absicherst

## Verwendung

1. Platziere den Feuchtesensor im Substrat deiner Pflanze.
2. Schließe die Pumpe an dein Wassersystem an.
3. Lade die Firmware auf das Board.
4. Starte das System.
5. Beobachte die Messwerte und prüfe die Bewässerung.
6. Kalibriere die Schwellwerte, wenn die automatische Bewässerung zu früh oder zu spät aktiviert wird.

Wenn du die Sensorwerte im seriellen Monitor siehst, kannst du die Messung schnell prüfen und den Bewässerungsalgorithmus anpassen.

## Kalibrierung

Damit dein Smart-Flower-Pot zuverlässig funktioniert, solltest du die Werte regelmäßig kalibrieren:

- trockene Erde messen
- feuchte Erde messen
- Schwellenwert passend setzen
- Pumpe und Bewässerungsdauer auf die echte Pflanzenlast abstimmen

Du wirst feststellen, dass unterschiedliche Substrate und Pflanzenarten verschiedene Feuchtigkeitswerte benötigen. Genau deshalb ist eine gute Kalibrierung wichtig.

## Wartung

Damit das System lange funktioniert:
- prüfe regelmäßig die Sensoren
- reinige den Feuchtesensor bei Verschmutzung
- kontrolliere die Pumpe auf Verstopfungen
- prüfe Leitungen und Anschlüsse
- achte auf Kondensation und Feuchtigkeit am Board

## Entwicklung und Mitwirkung

Du kannst aktiv zu diesem Projekt beitragen, indem du:
- Fehler meldest
- Verbesserungen vorschlägst
- neue Features einbaust
- die Dokumentation erweiterst
- neue Sensoren oder Hardware-Module integrierst

Wenn du etwas verbessern möchtest:
1. Forke das Repository
2. erstelle einen kurzen, sauberen Branch
3. implementiere deine Änderung
4. teste sie lokal
5. erstelle einen Pull Request mit einer verständlichen Beschreibung

## Lizenz

Bitte prüfe die Lizenzdatei im Repository. Wenn keine Lizenz vorhanden ist, solltest du vor der Veröffentlichung oder Nutzung eine passende Open-Source-Lizenz wählen, z. B. MIT oder GPL.

## Kontakt und Support

Wenn du Fragen hast, Fehler findest oder neue Ideen einbauen möchtest, kannst du ein Issue im Repository öffnen. Das Projekt ist ideal dafür, gemeinsam an einer robusten Lösung für intelligente Pflanzenbewässerung zu arbeiten.

## Fazit

Mit dem Smart-Flower-Pot kannst du eine praktische und nützliche IoT-Lösung bauen, die deinen Pflanzen im Alltag hilft. Du kombinierst dabei Hardware, Sensorik und Firmware zu einem vollständigen System, das du je nach Bedarf erweitern und optimieren kannst.

Wenn du möchtest, kann ich dir als Nächstes noch eine:
- kürzere Version für GitHub
- technischere Version mit mehr Hardware-Details
- Version mit konkreten Pinbelegungen für ESP32 oder Arduino
- komplett fertige README-Datei mit Projektstruktur und Build-Hinweisen
erstellen.

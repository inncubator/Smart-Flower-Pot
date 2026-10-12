# Funktionsübersicht – Flower Pot

## Projektziel
Das Flower-Pot-System überwacht den Bodenfeuchtezustand einer Pflanze, prüft den Ladezustand der Batterie und steuert bei Bedarf die Bewässerung automatisch. Die Messdaten werden über Blynk an die Cloud gesendet. Danach geht das Gerät in einen stromsparenden Deep-Sleep-Modus.

## Hardware- und Schnittstellenübersicht
- Mikrocontroller: ESP32-S3 USB OTG
- Bodenfeuchtesensor: analoger Sensor
- Pumpe: GPIO 35
- LED: GPIO 2
- Batterie-Management: Adafruit MAX17048 über I²C
- Kommunikation: Wi‑Fi + Blynk
- Speicher: EEPROM zur Speicherung von Parametern

## Wichtige Konfigurationswerte
- PUMP_PIN = 35
- SOIL_SENSOR_PIN = 7
- LED_PIN = 2
- PUMP_PWM = 170
- DRY = 2700
- HYDRATE = 1600

### Zusammenspiel und Funktionslogik

- `SOIL_SENSOR_PIN` liest den analogen Rohwert des Bodenfeuchtesensors. Der Messwert wird aus 20 Einzelmessungen gemittelt.
- `DRY` und `HYDRATE` legen die Kalibrierpunkte für die Umrechnung dieses Rohwerts in Prozent fest. Mit `100 × (DRY - SOIL) / (DRY - HYDRATE)` entspricht `DRY` (2700) genau 0 % und `HYDRATE` (1600) genau 100 %. Bei den dazwischenliegenden Messwerten steigt der berechnete Prozentwert entsprechend an.
- Die so berechnete Bodenfeuchte wird mit den konfigurierbaren Schwellwerten `lowerThreshold` und `upperThreshold` verglichen. Liegt sie unter dem unteren Schwellwert, beginnt die Bewässerung. Sie läuft, bis der obere Schwellwert erreicht ist. Der Abstand zwischen den beiden Schwellwerten bildet eine Hysterese: Kleine Messwertschwankungen nahe der Einschaltgrenze lösen nicht ständig ein Ein- und Ausschalten aus.
- `PUMP_PIN` steuert den Pumpenausgang. In der aktiven Bewässerungslogik startet die PWM bei 120, wird alle 250 ms um 10 erhöht und auf maximal 200 begrenzt. Eine Pumpenrunde dauert höchstens 5 Sekunden. Wird der obere Feuchteschwellwert nicht erreicht, wird die Pumpe ausgeschaltet, 5 Sekunden pausiert und danach erneut gemessen und gegebenenfalls eine weitere Runde gestartet.
- `PUMP_PWM = 170` ist zwar als Konstante definiert, wird in dieser aktiven PWM-Rampensteuerung derzeit nicht verwendet. Die tatsächliche Pumpenleistung wird stattdessen durch die Startleistung 120 und die Obergrenze 200 bestimmt.
- `LED_PIN` ist als Ausgang konfiguriert; in der aktuellen Mess- und Bewässerungslogik wird die LED jedoch nicht weiter angesteuert.

## Virtuelle Pins (Blynk)

| Pin-Nr | Richtung | Beschreibung | Datentyp | Einheit |
|---|---|---|---|---|
| V0 | Eingang | Schlaf-/Wake-Up-Intervall zwischen den Messzyklen | Integer | Stunden |
| V4 | Eingang | Unterer Feuchte-Schwellwert für Bewässerung | Integer | % |
| V5 | Eingang | Oberer Feuchte-Schwellwert für Bewässerung | Integer | % |
| V1 | Ausgabe | Ladezustand der Batterie | Integer | % |
| V2 | Ausgabe | Bodenfeuchte in Prozent | Float | % |
| V3 | Ausgabe | Batteriespannung | Float | V |

### Blynk-Logik zu den Pins
#### BLYNK_WRITE(V0)
- Liest das eingestellte Schlaf-/Wake-Up-Intervall
- Wenn der Wert 0 ist, wird auf 1 gesetzt
- Die Zeit wird in der EEPROM gespeichert
- Nach dem Schreiben wird die EEPROM committed

#### BLYNK_WRITE(V4)
- Setzt den unteren Feuchte-Schwellwert
- Prüft, ob der neue Wert gültig ist
- Wenn der Wert nicht zulässig ist, bleibt der bisherige gültige Wert erhalten
- Der neue Wert wird in der EEPROM gespeichert

#### BLYNK_WRITE(V5)
- Setzt den oberen Feuchte-Schwellwert
- Prüft, ob der neue Wert gültig ist
- Wenn der Wert nicht zulässig ist, bleibt der bisherige gültige Wert erhalten
- Der neue Wert wird in der EEPROM gespeichert

### 2. Sensormessung
#### readSensor(int *SOIL)
- Liest den Bodenfeuchtewert 20-mal hintereinander
- Bildet den Mittelwert aus den Messungen
- Speichert das Ergebnis in SOIL

### 3. Batterieüberwachung
#### readBattery(int *PERCENT, float *VOLTAGE)
- Liest den Ladezustand der Batterie aus dem MAX17048
- Liest die Batteriespannung
- Speichert beide Werte in PERCENT und VOLTAGE

### 4. Datensendung an Blynk
#### sendData(int *SOIL, int *PERCENT, float *VOLTAGE)
- Berechnet die Bodenfeuchte in Prozent mit:
  - 100 × (DRY - SOIL) / (DRY - HYDRATE)
- Schreibt folgende Daten an Blynk:
  - V1 = Batterie in %
  - V2 = Bodenfeuchte in %
  - V3 = Batteriespannung

## Programmablauf

### setup()
- Initialisiert die serielle Ausgabe
- Konfiguriert die Pins für Pumpe und LED
- Initialisiert den Analog-Eingang für den Bodenfeuchtesensor
- Startet I²C mit Wire.begin(47, 48)
- Initialisiert EEPROM
- Startet BlynkEdgent
- Initialisiert den MAX17048-Batteriemonitor

### loop()
- Prüft, ob ein Reset der Blynk-Konfiguration erforderlich ist
- Synchronisiert relevante virtuelle Pins mit Blynk
- Liest Bodenfeuchte und Batterie
- Sendet die Messdaten an die Cloud
- Prüft die gespeicherten Feuchte-Thresholds aus der EEPROM
- Falls der Boden zu trocken ist, startet der Code die Bewässerung
- Nach dem Bewässern geht das Gerät in Deep Sleep

## Bewässerungslogik
Wenn soil_percent unter dem unteren Schwellwert liegt, wird die Pumpe aktiviert:

1. Die Pumpe wird mit PWM gestartet
2. Die Pumpleistung wird schrittweise erhöht
3. Die Bodenfeuchte wird in kurzen Intervallen erneut gemessen
4. Sobald der obere Grenzwert erreicht ist, stoppt die Pumpe
5. Wenn der Boden weiterhin trocken bleibt, startet ein weiterer Bewässerungszyklus
6. Nach dem Ablauf erfolgt eine kurze Pause

Das System versucht, die Bewässerung so zu steuern, dass der Boden nach der Pumpe wieder in den gewünschten Feuchtebereich kommt, ohne die Pumpe übermäßig lange laufen zu lassen.

## Energiesparmodus (Deep Sleep)
Nach dem Mess- und Bewässerungszyklus wird der ESP32 in Deep Sleep gesetzt:

- `esp_sleep_enable_timer_wakeup(EEPROM.read(0) * 60 * 60 * 1000 * 1000);`
- Dadurch wird der Schlafzeitraum aus der EEPROM ausgelesen und in Mikrosekunden umgerechnet
- Blynk und Wi‑Fi werden abgeschaltet
- Das Gerät bleibt über die definierte Zeit in einem sehr stromsparenden Modus

## Kurzfassung
Das Flower-Pot-System misst regelmäßig den Bodenfeuchtewert, überwacht die Batterie, zeigt die Daten in Blynk an und startet bei Bedarf automatisch die Bewässerung. Danach geht das Gerät wieder in Deep Sleep, um Energie zu sparen und den Betrieb über längere Zeit stabil zu halten.

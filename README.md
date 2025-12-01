# tasmota-seplos-driver

Driver to connect seplos bms to mqtt  
Additionally all values visible online

All implementations are based on the original seplos documentation:  
'seplos-bms-communication-protocol-v2-0.pdf'

v0.1 - First implementation  
>I really do not know if the len and hash implementation is correct, but it works   
  
  
Used parts:  
>1 x [Esp32 Dev board](http://www.amazon.de/dp/B071P98VTG/)  
>1 x [TTL Zu RS485 Adapter 485 Serieller Port UART Level Converter Modul 3.3V 5V](https://www.amazon.de/dp/B07DJ4TGY3/)  


https://forum.drbacke.de/viewtopic.php?t=5454

## PlatformIO: Schritt-für-Schritt-Anleitung (T-Display-S3)

1. **PlatformIO installieren**  
   - VS Code: [PlatformIO IDE Extension](https://platformio.org/install/ide?install=vscode) installieren.  
   - Alternativ CLI: `pip install -U platformio`.

2. **Repo öffnen**  
   - In VS Code `File -> Open Folder` und dieses Projekt wählen.  
   - CLI: im Projektordner arbeiten (`platformio.ini` liegt im Root).

3. **Board/Environment wählen**  
   - Environment `t-display-s3` ist in `platformio.ini` vorkonfiguriert (Board `esp32s3`, 16 MB Flash, PSRAM, USB-CDC, LovyanGFX).

4. **Abhängigkeiten holen**  
   - VS Code: „PlatformIO: Build“ ausführen (lädt Libraries automatisch).  
   - CLI: `pio run -e t-display-s3`.

5. **Gerät verbinden**  
   - T-Display-S3 per USB-C anschließen (USB-CDC aktiv).  
   - Unter „PlatformIO: Devices“ den Port prüfen (z. B. `/dev/ttyACM0` oder COMx).

6. **Flashen**  
   - VS Code: „PlatformIO: Upload“ im Environment `t-display-s3`.  
   - CLI: `pio run -e t-display-s3 -t upload` (Port bei Bedarf mit `-p` setzen).

7. **Seriellen Monitor öffnen**  
   - VS Code: „PlatformIO: Monitor“ (115200 Baud).  
   - CLI: `pio device monitor -b 115200`.

8. **Build-/Pin-Einstellungen anpassen (optional)**  
   - Pins/Display: in `src/display.cpp` (SPI, DC, CS, RST, BL).  
   - UART RS485: Pins in `src/main.cpp` (`BMS_UART_RX_PIN`, `BMS_UART_TX_PIN`).  
   - Build-Flags/Flash/PSRAM: in `platformio.ini` unter `[env:t-display-s3]`.

9. **Erwartetes Verhalten**  
   - Display initialisiert beim Start, zeigt Pack-Spannung/Strom, SOC-Balken, Temperaturen und Zell-Min/Max an.  
   - Daten stammen derzeit aus dem Mock (`mockUpdateFromBms()`), können später durch echte BMS-Pakete ersetzt werden.

---

# 🎧 ESP32-S3 Internet Radio Controller (PCM5102)

A lightweight web-controlled internet radio built using **ESP32-S3** and **PCM5102 I2S DAC**.
It supports streaming radio stations, saving presets, volume control, and a simple web UI.

---

## 📌 Features

* 🌐 Web-based control panel (mobile-friendly)
* 📻 Internet radio streaming (HTTP/AAC/MP3 streams)
* 💾 Save up to **10 preset stations** in flash memory
* 🔊 Volume control via web slider
* 🔁 Auto reconnect stream handling (basic)
* 💡 RGB status indicator (NeoPixel)
* ⚡ Persistent settings using ESP32 Preferences (NVS)

---

## 🧰 Hardware Required

* ESP32-S3 board
* PCM5102 I2S DAC module
* Speaker / amplifier (connected to PCM5102 output)
* Optional: NeoPixel LED (status indicator)

---

## 🔌 Wiring (ESP32-S3 → PCM5102)

| PCM5102 Pin | ESP32-S3 Pin |
| ----------- | ------------ |
| BCK (BCLK)  | GPIO 5       |
| LCK (LRC)   | GPIO 6       |
| DIN (DATA)  | GPIO 4       |
| GND         | GND          |
| VCC         | 3.3V / 5V    |

---

## 📡 Default Stream

```
http://stream.radioparadise.com/aac-128
```

You can replace it via web UI or code.

---

## 🌐 Web Interface

After connecting to WiFi, open the Serial Monitor to get the IP address, then access:

```
http://<esp32-ip>/
```

### Controls:

* 🎚 Volume slider (0–21)
* 📻 Save station name + URL (10 slots)
* ▶ Play button for each preset

---

## ⚙️ Configuration

Edit WiFi credentials:

```cpp
const char* ssid = "wifi_slow2";
const char* password = "";
```

---

## 💾 Data Stored in Flash

Stored using ESP32 Preferences (NVS):

* Current volume
* Current playing URL
* 10 preset stations (name + URL)

---

## 📦 Libraries Used

Make sure you install:

* `Audio` (ESP32 Audio Library by schreibfaul1)
* `WiFi`
* `WebServer`
* `Preferences`

---

## 🚦 Status LED Behavior

| State               | Color    |
| ------------------- | -------- |
| Boot / disconnected | 🔴 Red   |
| WiFi connected      | 🟢 Green |
| Streaming audio     | 🔵 Blue  |

---

## 🧠 Notes

* PCM5102 works best with stable 3.3V logic signals
* Some streams may require HTTPS (not supported in this simple setup)
* If stream stops, reload page or re-select station
* Designed for simple low-latency internet radio use

---

## 📷 UI Preview

*(Optional: you can add screenshot later)*

---

## 📜 License

MIT License — feel free to modify and use.

---

## 🔧 Future Ideas

* Auto reconnect stream (full watchdog recovery)
* Spotify / Icecast metadata display
* Rotary encoder control
* Better UI (React / SPA version)
* Playlist grouping

---

#include "Arduino.h"
#include "WiFi.h"
#include "Audio.h"
#include "WebServer.h"
#include "Preferences.h"

#define I2S_DOUT      4
#define I2S_BCLK      5
#define I2S_LRC       6
#define RGB_PIN       48

const char* ssid = "wifi_slow2";
const char* password = "";

Audio audio;
WebServer server(80);
Preferences preferences;

String streamUrls[10];
String streamNames[10];
String currentUrl = "http://stream.radioparadise.com/aac-128";
int currentVolume = 12;

void loadSettings() {
  preferences.begin("radio-pref", false);
  currentVolume = preferences.getInt("volume", 12);
  currentUrl = preferences.getString("cur_url", "http://stream.radioparadise.com/aac-128");
  for (int i = 0; i < 10; i++) {
    String keyUrl = "url" + String(i);
    String keyName = "name" + String(i);
    streamUrls[i] = preferences.getString(keyUrl.c_str(), "");
    streamNames[i] = preferences.getString(keyName.c_str(), "Slot " + String(i + 1));
  }
  preferences.end();
}

void saveSlot(int slot, String name, String url) {
  if (slot < 0 || slot >= 10) return;
  streamNames[slot] = name;
  streamUrls[slot] = url;
  preferences.begin("radio-pref", false);
  String keyUrl = "url" + String(slot);
  String keyName = "name" + String(slot);
  preferences.putString(keyUrl.c_str(), url);
  preferences.putString(keyName.c_str(), name);
  preferences.end();
}

void saveVolume(int vol) {
  preferences.begin("radio-pref", false);
  preferences.putInt("volume", vol);
  preferences.end();
}

void saveCurrentUrl(String url) {
  preferences.begin("radio-pref", false);
  preferences.putString("cur_url", url);
  preferences.end();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<style>body{font-family:sans-serif;background:#121212;color:#e0e0e0;text-align:center;padding:10px;}";
  html += ".card{background:#1e1e1e;padding:15px;border-radius:12px;max-width:500px;margin:auto;box-shadow:0 4px 10px rgba(0,0,0,0.5);}";
  html += "h1{color:#1db954;font-size:24px;}h2{font-size:18px;margin-top:20px;color:#fff;}";
  html += "input[type=range]{width:90%;margin:15px 0;}";
  html += "input[type=text]{width:80%;padding:8px;border-radius:6px;border:1px solid #333;background:#2a2a2a;color:#fff;margin:4px 0;font-size:14px;}";
  html += "button{background:#1db954;color:#fff;border:none;padding:8px 12px;border-radius:6px;cursor:pointer;font-weight:bold;margin:4px;}";
  html += "button.play{background:#007bff;}button.save{background:#28a745;}";
  html += ".slot-row{background:#252525;padding:10px;margin:8px 0;border-radius:8px;text-align:left;}";
  html += ".playing{color:#1db954;font-weight:bold;margin:10px 0;word-break:break-all;}</style></head><body>";
  html += "<div class='card'><h1>ESP32 Radio Controller</h1>";
  html += "<div class='playing'>Playing: " + currentUrl + "</div>";
  html += "<form action='/setvol' method='GET'>";
  html += "<label>Volume: </label><input type='range' name='vol' min='0' max='21' value='" + String(currentVolume) + "' onchange='this.form.submit()'>";
  html += "</form>";
  
  html += "<h2>Preset Streams (1-10)</h2>";
  for (int i = 0; i < 10; i++) {
    html += "<div class='slot-row'>";
    html += "<form action='/saveslot' method='GET'>";
    html += "<input type='hidden' name='slot' value='" + String(i) + "'>";
    html += "<strong>#" + String(i + 1) + "</strong><br>";
    html += "Name: <input type='text' name='name' value='" + streamNames[i] + "' style='width:60%;'><br>";
    html += "URL: <input type='text' name='url' value='" + streamUrls[i] + "' style='width:80%;'><br>";
    html += "<button type='submit' class='save'>Save</button>";
    if (streamUrls[i] != "") {
      html += "<button type='button' class='play' onclick=\"location.href='/play?url=' + encodeURIComponent('" + streamUrls[i] + "')\">Play</button>";
    }
    html += "</form></div>";
  }
  
  html += "</div></body></html>";
  server.send(200, "text/html", html);
}

void handleSetVol() {
  if (server.hasArg("vol")) {
    currentVolume = server.arg("vol").toInt();
    audio.setVolume(currentVolume);
    saveVolume(currentVolume);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleSaveSlot() {
  if (server.hasArg("slot") && server.hasArg("name") && server.hasArg("url")) {
    int slot = server.arg("slot").toInt();
    String name = server.arg("name");
    String url = server.arg("url");
    saveSlot(slot, name, url);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handlePlay() {
  if (server.hasArg("url")) {
    currentUrl = server.arg("url");
    saveCurrentUrl(currentUrl);
    audio.connecttohost(currentUrl.c_str());
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  pinMode(RGB_PIN, OUTPUT);
  neopixelWrite(RGB_PIN, 64, 0, 0);

  WiFi.disconnect();
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  neopixelWrite(RGB_PIN, 0, 64, 0);

  loadSettings();

  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audio.setVolume(currentVolume);
  audio.connecttohost(currentUrl.c_str());

  server.on("/", handleRoot);
  server.on("/setvol", handleSetVol);
  server.on("/saveslot", handleSaveSlot);
  server.on("/play", handlePlay);
  server.begin();
}

void loop() {
  audio.loop();
  server.handleClient();

  static unsigned long lastCheck = 0;
  if (millis() - lastCheck > 250) {
    lastCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      neopixelWrite(RGB_PIN, 64, 0, 0);
    } else if (audio.isRunning()) {
      neopixelWrite(RGB_PIN, 0, 0, 64);
    } else {
      neopixelWrite(RGB_PIN, 0, 64, 0);
    }
  }
}

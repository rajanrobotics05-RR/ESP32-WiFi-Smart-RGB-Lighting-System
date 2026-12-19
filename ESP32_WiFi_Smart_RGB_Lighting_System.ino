
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// WS2812B settings
#define LED_PIN 18
#define NUM_LEDS 16

Adafruit_NeoPixel strip(
  NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800
);

WebServer server(80);

// RGB colour values
uint8_t redValue = 255;
uint8_t greenValue = 0;
uint8_t blueValue = 0;

uint8_t brightnessValue = 100;

bool ledsOn = true;
String currentEffect = "solid";

unsigned long previousEffectTime = 0;
uint16_t rainbowPosition = 0;
bool blinkState = false;

// Dashboard
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics RGB Lighting</title>
<style>
body {
  background:#101820;
  color:white;
  font-family:Arial;
  text-align:center;
  padding:15px;
}
.container {
  max-width:450px;
  margin:auto;
  background:#1e2b38;
  padding:20px;
  border-radius:16px;
}
h2 { color:#ff4545; }
.card {
  background:#263c50;
  padding:16px;
  margin:14px 0;
  border-radius:12px;
}
input[type=color] {
  width:100px;
  height:60px;
  border:0;
  background:transparent;
}
input[type=range] { width:90%; }
select,button {
  padding:12px;
  border:0;
  border-radius:8px;
  font-size:16px;
  margin:6px;
}
button {
  background:#1769aa;
  color:white;
}
.off { background:#d62828; }
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
</style>
</head>
<body>
<div class="container">
<h2>RAJAN ROBOTICS</h2>
<h3>Wi-Fi Smart RGB Lighting</h3>

<div class="card">
<h3>Select LED Colour</h3>
<input type="color" id="colour" value="#ff0000">
<br>
<button onclick="applyColour()">APPLY COLOUR</button>
</div>

<div class="card">
<h3>Brightness</h3>
<input type="range" id="brightness"
 min="1" max="100" value="100"
 oninput="brightnessValue.innerText=this.value">
<p><span id="brightnessValue">100</span>%</p>
<button onclick="applyBrightness()">SET BRIGHTNESS</button>
</div>

<div class="card">
<h3>Lighting Effects</h3>
<select id="effect">
<option value="solid">Solid Colour</option>
<option value="rainbow">Rainbow</option>
<option value="cycle">Colour Cycle</option>
<option value="blink">Blinking</option>
</select>
<br>
<button onclick="applyEffect()">START EFFECT</button>
</div>

<div class="card">
<button onclick="sendCommand('/on')">LED ON</button>
<button class="off" onclick="sendCommand('/off')">LED OFF</button>
</div>

<p id="status">Ready</p>
<div class="footer">Vision to Reality<br>Rajan Robotics</div>
</div>

<script>
async function sendCommand(path) {
  try {
    const response = await fetch(path);
    if (!response.ok) throw new Error();
    document.getElementById('status').innerText =
      'Command successful';
  } catch(e) {
    document.getElementById('status').innerText =
      'Connection error';
  }
}

function applyColour() {
  const value = document.getElementById('colour').value.substring(1);
  sendCommand('/color?value=' + value);
}

function applyBrightness() {
  const value = document.getElementById('brightness').value;
  sendCommand('/brightness?value=' + value);
}

function applyEffect() {
  const mode = document.getElementById('effect').value;
  sendCommand('/effect?mode=' + mode);
}
</script>
</body>
</html>
)rawliteral";

// Display selected solid colour
void showSolidColour() {
  uint32_t colour = strip.Color(
    redValue, greenValue, blueValue
  );
  strip.fill(colour);
  strip.show();
}

// Rainbow animation
void showRainbow() {
  for (int i = 0; i < NUM_LEDS; i++) {
    uint16_t hue =
      rainbowPosition + (i * 65536UL / NUM_LEDS);

    strip.setPixelColor(
      i,
      strip.gamma32(strip.ColorHSV(hue))
    );
  }

  strip.show();
  rainbowPosition += 256;
}

// Whole-strip colour cycle
void showColourCycle() {
  uint32_t colour =
    strip.gamma32(strip.ColorHSV(rainbowPosition));

  strip.fill(colour);
  strip.show();

  rainbowPosition += 512;
}

// Blinking animation
void showBlink() {
  if (blinkState) {
    showSolidColour();
  } else {
    strip.clear();
    strip.show();
  }

  blinkState = !blinkState;
}

// HTTP handlers
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

void handleColour() {
  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing colour");
    return;
  }

  String value = server.arg("value");

  if (value.length() != 6) {
    server.send(400, "text/plain", "Invalid colour");
    return;
  }

  char* endPtr;
  unsigned long colour = strtoul(
    value.c_str(), &endPtr, 16
  );

  if (*endPtr != '\0') {
    server.send(400, "text/plain", "Invalid colour");
    return;
  }

  redValue = (colour >> 16) & 0xFF;
  greenValue = (colour >> 8) & 0xFF;
  blueValue = colour & 0xFF;

  currentEffect = "solid";
  ledsOn = true;
  showSolidColour();

  server.send(200, "text/plain", "Colour updated");
}

void handleBrightness() {
  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing brightness");
    return;
  }

  int value = server.arg("value").toInt();

  if (value < 1 || value > 100) {
    server.send(400, "text/plain", "Invalid brightness");
    return;
  }

  brightnessValue = map(value, 1, 100, 1, 255);
  strip.setBrightness(brightnessValue);

  if (currentEffect == "solid" && ledsOn) {
    showSolidColour();
  }

  server.send(200, "text/plain", "Brightness updated");
}

void handleEffect() {
  if (!server.hasArg("mode")) {
    server.send(400, "text/plain", "Missing effect");
    return;
  }

  String mode = server.arg("mode");

  if (mode != "solid" &&
      mode != "rainbow" &&
      mode != "cycle" &&
      mode != "blink") {
    server.send(400, "text/plain", "Invalid effect");
    return;
  }

  currentEffect = mode;
  ledsOn = true;
  previousEffectTime = millis();
  rainbowPosition = 0;
  blinkState = true;

  if (currentEffect == "solid") {
    showSolidColour();
  }

  server.send(200, "text/plain", "Effect selected");
}

void handleOn() {
  ledsOn = true;

  if (currentEffect == "solid") {
    showSolidColour();
  }

  server.send(200, "text/plain", "LEDs ON");
}

void handleOff() {
  ledsOn = false;
  strip.clear();
  strip.show();

  server.send(200, "text/plain", "LEDs OFF");
}

// Update animations without blocking
void updateEffects() {
  if (!ledsOn) return;

  unsigned long now = millis();

  if (currentEffect == "rainbow" &&
      now - previousEffectTime >= 30) {
    previousEffectTime = now;
    showRainbow();
  }

  else if (currentEffect == "cycle" &&
           now - previousEffectTime >= 50) {
    previousEffectTime = now;
    showColourCycle();
  }

  else if (currentEffect == "blink" &&
           now - previousEffectTime >= 500) {
    previousEffectTime = now;
    showBlink();
  }
}

void setup() {
  Serial.begin(115200);

  strip.begin();
  strip.setBrightness(brightnessValue);
  strip.clear();
  strip.show();

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Wi-Fi Smart RGB Lighting");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.print("Wi-Fi SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/color", handleColour);
  server.on("/brightness", handleBrightness);
  server.on("/effect", handleEffect);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();

  showSolidColour();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
  updateEffects();
}

#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <WiFiClientSecure.h>

// ===== Wi-Fi Credentials =====
const char* ssid = "YOUR WIFI NAME";
const char* password = "YOUR WIFI PASSWORD"

// ===== SMS Movers API Credentials =====
const char* smApiKey   = "YOUR_SMSMOVERS_API_KEY";   // Replace with your API key
const char* smSenderID = "SMSMOVER";                 // Sender ID registered in SMS Movers
const char* smPhone    = "+2547********";            // Target phone number

// ===== Webserver =====
WebServer server(80);

// Simple HTML page with Send SMS button
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 SMS Sender</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
</head>
<body>
  <h1>Send SMS from ESP32</h1>
  <button onclick="sendSMS()">Send Test SMS</button>
  <p id="status"></p>
<script>
async function sendSMS() {
  const resp = await fetch('/send');
  const text = await resp.text();
  document.getElementById('status').innerText = text;
}
</script>
</body>
</html>
)rawliteral";

// ===== URL ENCODER =====
String urlencode(String str) {
  String encoded = "";
  char c;
  char code0;
  char code1;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (isalnum(c)) {
      encoded += c;
    } else if (c == ' ') {
      encoded += "%20";
    } else {
      encoded += '%';
      code0 = (c >> 4) & 0xF;
      code1 = c & 0xF;
      encoded += char(code0 + (code0 > 9 ? 'A' - 10 : '0'));
      encoded += char(code1 + (code1 > 9 ? 'A' - 10 : '0'));
    }
  }
  return encoded;
}

// ===== SEND SMS USING SMS MOVERS API =====
void sendSMS(String msg) {

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;
    client.setInsecure(); // ignore SSL certificate

    HTTPClient https;

    if (https.begin(client, "https://smsmovers.com/api/sendsms")) {

      https.addHeader("Content-Type", "application/x-www-form-urlencoded");

      String postData =
          "api_key="  + String(smApiKey) +
          "&sender_id=" + String(smSenderID) +
          "&phone="   + String(smPhone) +
          "&message=" + urlencode(msg);

      int httpResponseCode = https.POST(postData);

      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
      Serial.println(https.getString());

      https.end();

    } else {
      Serial.println("HTTPS connection failed!");
    }

  } else {
    Serial.println("WiFi not connected!");
  }
}

// ===== Webserver Handlers =====
void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleSendSMS() {
  sendSMS("Test SMS from ESP32 via SMS Movers.");
  server.send(200, "text/plain", "SMS Sent (Check Serial Output)");
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi ");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\nConnected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/send", handleSendSMS);
  server.begin();

  Serial.println("Webserver started");
}

// ===== Loop =====
void loop() {
  server.handleClient();
}


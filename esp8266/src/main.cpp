#include <Arduino.h>
#include <ESP8266WiFi.h>

#include <ArduinoJson.h>

#include "Request.hpp"

// Hotspot credentials (AP)
const char *ap_ssid = "Light Controller";
const char *ap_password = "password123";

WiFiServer server(80);

enum class ConnectionState
{
  INIT,
  AP_MODE,
  STA_MODE
};

ConnectionState currState = ConnectionState::INIT;

void startAPMode()
{
  WiFi.softAP(ap_ssid, ap_password);

  IPAddress IP = WiFi.softAPIP();
  Serial.println("Soft AP Mode Enabled");
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.begin();

  currState = ConnectionState::AP_MODE;
}

void startSTAMode(String ssid, String password)
{
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Router...");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nSTA Mode Connected");
  Serial.print("STA IP Address: ");
  Serial.println(WiFi.localIP());

  currState = ConnectionState::STA_MODE;
}

void sendJsonRes(WiFiClient client, JsonDocument doc)
{
  String output;
  serializeJson(doc, output);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-type: application/json");
  client.println("Connection: close");
  client.println();
  client.println(output);
  client.println();

  client.stop();
}

void sendHtmlRes(WiFiClient client)
{
  client.println("HTTP/1.1 200 OK");
  client.println("Content-type: text/html");
  client.println("Connection: close");
  client.println();
  client.println("<html><body>");
  client.println("<button onclick=\"sendReq()\">Send Request</button><script>function sendReq() {fetch('/init', {method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid: 'SSID_HERE', password: 'PASS_HERE'})})}</script>");
  client.println("</body></html>");
  client.println();

  client.stop();
}

void setup()
{
  Serial.begin(9600);

  WiFi.mode(WIFI_AP_STA);

  startAPMode();
}

void loop()
{
  WiFiClient client = server.available();

  if (client)
  {
    Request req(client);

    Serial.println(req.path);

    if (req.path.indexOf("/init") == 0)
    {
      JsonDocument doc;
      deserializeJson(doc, req.bodyStr);

      String ssid = doc["ssid"];
      String password = doc["password"];

      Serial.println("SSID: " + ssid);
      Serial.println("Password: " + password);

      startSTAMode(ssid, password);

      sendJsonRes(client, doc);
    }
    else if (req.path.indexOf("/") == 0)
    {
      sendHtmlRes(client);
    }
  }
}

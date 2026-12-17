// Paso 5: funcionalidad del paso 4 con aprovisionamiento por WiFi.
#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <esp_sleep.h>
#include <esp_system.h>
#include "Adafruit_SHT31.h"
#include "LovyanGFX.h"

#define TIEMPO_SLEEP (5 * 60 * 1000000ULL)
#define VBAT_PIN 34
#define BOTON_RESET 35

// En la T-Display, GPIO 35 tiene un pull-up externo: en reposo es HIGH y al pulsar es LOW.
const unsigned long TIEMPO_BORRADO_MS = 5000;
const char* ESPACIO_CONFIG = "datalogger";
const char* CLAVE_CONFIG = "config";
struct Configuracion {
  char red[33];
  char contrasena[64];
  char url[513]; // Conserva el formato de la configuracion guardada anteriormente.
};

Configuracion configuracion = {};
Preferences preferencias;
WebServer servidor(80);
DNSServer dns;
LGFX tft;
Adafruit_SHT31 sht31 = Adafruit_SHT31();
RTC_DATA_ATTR bool estado = false;

uint16_t violeta = tft.color565(234, 0, 255);
uint16_t azul_claro = tft.color565(0, 183, 255);
uint16_t gris = tft.color565(122, 122, 122);

void dormir();
void mostrarError(const char* mensaje);
bool revisarBoton();
bool cargarConfiguracion();
void iniciarAprovisionamiento();
void guardarConfiguracion();
bool conectarWiFi();
float leerBateria();
void enviarDatos(float temperatura, float humedad, float bateria);
void apagarPantalla();
void mostrarBienvenida();

void setup() {  Serial.begin(115200);
  pinMode(BOTON_RESET, INPUT);
  WiFi.persistent(false);
  tft.init();
  tft.setRotation(0);
  tft.setBrightness(128);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);

  if (!preferencias.begin(ESPACIO_CONFIG, false)) {
    mostrarError("ERROR MEMORIA");
    dormir();
  }

  if (revisarBoton()) {
    if (!preferencias.clear()) {
      mostrarError("ERROR BORRADO");
      dormir();
    }
    Serial.println("Configuracion borrada");
  }

  if (!cargarConfiguracion()) {
    iniciarAprovisionamiento();
  }
  preferencias.end();
  Serial.printf("Configuracion cargada. Red WiFi: %s\n", configuracion.red);

  if (!sht31.begin(0x44)) {
    mostrarError("ERROR SENSOR");
    Serial.println("No se encontro el sensor SHT31");
    dormir();
  }
  Serial.println("Sensor SHT31 detectado (0x44)");

  String mensaje = "Start...................";
  for (size_t i = 0; i < mensaje.length(); i++) {
    tft.print(mensaje[i]);
    delay(150);
  }
  delay(200);

  float h = sht31.readHumidity();
  float t = sht31.readTemperature();
  float bateria = leerBateria();
  estado = !estado;
  uint16_t fondo = estado ? TFT_BLACK : TFT_WHITE;

  Serial.printf("Temp: %.1f C, Hum: %.1f %%, Bat: %.2f V\n", t, h, bateria);
  tft.fillScreen(fondo);
  tft.setCursor(20, 20);
  tft.setTextColor(gris, fondo);
  tft.setTextSize(3.1);
  tft.print("Temp:");
  tft.println("C");
  tft.setCursor(10, 60);
  tft.setTextColor(violeta, fondo);
  tft.setTextSize(5.3);
  tft.print(t, 1);
  tft.setCursor(20, 120);
  tft.setTextColor(gris, fondo);
  tft.setTextSize(3.1);
  tft.print("Hum:");
  tft.println("%");
  tft.setCursor(10, 160);
  tft.setTextColor(azul_claro, fondo);
  tft.setTextSize(5.3);
  tft.print(h, 1);

  if (!isnan(t) && !isnan(h)) {
    if (conectarWiFi()) {
      enviarDatos(t, h, bateria);
      WiFi.disconnect(true);
    }
  }
  else {
    Serial.println("Error al leer el sensor SHT31");
    mostrarError("ERROR LECTURA");
  }

  dormir();
}

void loop() {
  // El ESP32 reinicia setup() al despertar del deep sleep.
}

void mostrarError(const char* mensaje) {
  Serial.println(mensaje);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(2);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.println(mensaje);
}

void mostrarBienvenida() {
  tft.fillScreen(TFT_BLACK);
  // Termometro y gota dibujados con formas porque la fuente no incluye emojis.
  tft.fillRoundRect(91, 6, 8, 28, 4, TFT_RED);
  tft.fillCircle(95, 38, 8, TFT_RED);
  tft.fillRoundRect(94, 12, 2, 22, 1, TFT_WHITE);
  tft.fillTriangle(145, 6, 136, 28, 154, 28, azul_claro);
  tft.fillCircle(145, 32, 11, azul_claro);
  tft.setTextDatum(top_center);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Configura tu", 120, 58);
  tft.setFont(&fonts::FreeSansBold9pt7b);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("nuevo datalogger", 120, 92);
  delay(3000);
  tft.setFont(&fonts::Font0);
  tft.setTextDatum(top_left);
}

bool revisarBoton() {
  if (digitalRead(BOTON_RESET) != LOW) {
    return false;
  }
  Serial.println("Mantenga el boton 5 segundos para borrar la configuracion");
  tft.setRotation(1);
  tft.setCursor(0, 0);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println("Presiona el");
  tft.println("boton derecho ");
  tft.println("5 segundos para ");
  tft.println("borrar la");
  tft.println("configuracion");
  unsigned long inicio = millis();
  while (digitalRead(BOTON_RESET) == LOW) {
    if (millis() - inicio >= TIEMPO_BORRADO_MS) {
      unsigned long ultimoPunto = millis();
      while (digitalRead(BOTON_RESET) == LOW) {
        if (millis() - ultimoPunto >= 1000) {
          tft.print(".");
          ultimoPunto = millis();
        }
        delay(20);
      }
      tft.setRotation(0);
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      return true;
    }
    delay(20);
  }
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  return false;
}

bool cargarConfiguracion() {
  if (preferencias.getBytesLength(CLAVE_CONFIG) != sizeof(configuracion) ||
    preferencias.getBytes(CLAVE_CONFIG, &configuracion, sizeof(configuracion)) != sizeof(configuracion)) {
    return false;
  }
  return configuracion.red[0] != '\0' &&
    memchr(configuracion.red, '\0', sizeof(configuracion.red)) != nullptr &&
    memchr(configuracion.contrasena, '\0', sizeof(configuracion.contrasena)) != nullptr &&
    memchr(configuracion.url, '\0', sizeof(configuracion.url)) != nullptr;
}

void iniciarAprovisionamiento() {
  const char nombreAP[] = "datalogger";
  const char claveAP[] = "datalogger_abierto";

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(nombreAP, claveAP)) {
    mostrarError("ERROR PORTAL");
    dormir();
  }
  if (!dns.start(53, "*", WiFi.softAPIP())) {
    mostrarError("ERROR DNS");
    dormir();
  }
  if (!MDNS.begin("datalogger")) {
    Serial.println("Error al iniciar mDNS; use la direccion IP del portal");
  }

  Serial.printf("Red de configuracion: %s\nClave temporal: %s\n"
    "Abra http://datalogger.local o http://%s\n",
    nombreAP, claveAP, WiFi.softAPIP().toString().c_str());
  tft.setRotation(1);
  mostrarBienvenida();
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println("WiFi:");
  tft.setTextSize(3);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println(nombreAP);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println("Clave:");
  tft.setTextSize(3);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println(claveAP);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println("Abre:");
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.println("datalogger.local");
  servidor.on("/", HTTP_GET, []() {
    servidor.send(200, "text/html; charset=utf-8", R"HTML(
<!doctype html><html lang="es"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Configurar datalogger</title>
<style>
*{box-sizing:border-box}
body{margin:0;padding:16px;font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;background:#f0f4f8;color:#1a202c}
main{max-width:480px;margin:0 auto;background:#fff;padding:20px;border-radius:12px;box-shadow:0 2px 8px rgba(0,0,0,.12)}
h1{margin:0 0 16px;font-size:clamp(1.3rem,5vw,1.7rem)}
label{display:block;margin-bottom:16px;font-weight:600}
input{display:block;width:100%;margin-top:6px;padding:12px;font-size:16px;border:1px solid #a0aec0;border-radius:8px}
button{width:100%;padding:14px;font-size:1.05rem;font-weight:600;color:#fff;background:#0b7285;border:0;border-radius:8px}
</style>
<main>
<h1>Configurar datalogger</h1>
<form action="/guardar" method="post">
<label>Nombre de la red WiFi (SSID)
<input name="red" maxlength="32" required autocapitalize="none" autocorrect="off"></label>
<label>Contraseña WiFi (vacía si la red es abierta)
<input name="contrasena" type="password" maxlength="63"></label>
<label>URL del despliegue web de Google Apps Script
<input name="url" type="text" maxlength="512" required autocapitalize="none" autocorrect="off"></label>
<button type="submit">Guardar y reiniciar</button>
</form>
</main></html>)HTML");
    });
  servidor.on("/guardar", HTTP_POST, guardarConfiguracion);
  servidor.onNotFound([]() {
    if (servidor.method() == HTTP_GET) {
      servidor.sendHeader("Location", "http://datalogger.local/", true);
      servidor.send(302, "text/plain", "Abra el portal de configuracion.");
    }
    else {
      servidor.send(404, "text/plain", "No encontrado");
    }
    });
  servidor.begin();
  while (true) {
    dns.processNextRequest();
    servidor.handleClient();
    delay(10);
  }
}

void guardarConfiguracion() {
  if (!servidor.hasArg("red") || !servidor.hasArg("contrasena") || !servidor.hasArg("url")) {
    servidor.send(400, "text/plain; charset=utf-8", "Faltan datos.");
    return;
  }
  String red = servidor.arg("red");
  String contrasena = servidor.arg("contrasena");
  String url = servidor.arg("url");
  if (red.length() == 0 || red.length() >= sizeof(configuracion.red) ||
    contrasena.length() >= sizeof(configuracion.contrasena) ||
    (contrasena.length() > 0 && contrasena.length() < 8)) {
    servidor.send(400, "text/plain; charset=utf-8",
      "Datos invalidos. Revise el SSID y la clave WiFi.");
    return;
  }
  if (url.length() >= sizeof(configuracion.url)) {
    servidor.send(400, "text/plain; charset=utf-8",
      "La URL no puede superar los 512 caracteres.");
    return;
  }

  Configuracion nueva = {};
  red.toCharArray(nueva.red, sizeof(nueva.red));
  contrasena.toCharArray(nueva.contrasena, sizeof(nueva.contrasena));
  url.toCharArray(nueva.url, sizeof(nueva.url));
  if (preferencias.putBytes(CLAVE_CONFIG, &nueva, sizeof(nueva)) != sizeof(nueva)) {
    Serial.println("Error al guardar la configuracion");
    servidor.send(500, "text/plain; charset=utf-8", "Error al guardar. Intente nuevamente.");
    return;
  }
  servidor.send(200, "text/html; charset=utf-8",
    "<p>Configuración guardada. El datalogger se reiniciará.</p>");
  delay(1500);
  ESP.restart();
}

bool conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }
  WiFi.mode(WIFI_STA);
  Serial.printf("Conectando a WiFi: %s\n", configuracion.red);
  WiFi.begin(configuracion.red, configuracion.contrasena);
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 10000) {
    delay(250);
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("WiFi conectado. IP: %s, senal: %d dBm\n",
      WiFi.localIP().toString().c_str(), WiFi.RSSI());
    return true;
  }
  Serial.println("No se pudo conectar a WiFi");
  WiFi.disconnect(true);
  return false;
}

float leerBateria() {
  uint32_t lectura = analogRead(VBAT_PIN);
  return (lectura / 4095.0) * 2.0 * 3.3;
}

void enviarDatos(float temperatura, float humedad, float bateria) {
  String url = configuracion.url;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  if (!http.begin(client, url)) {
    Serial.println("No se pudo iniciar la conexion HTTPS");
    return;
  }
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(10000);
  String json = "{\"temperature\":" + String(temperatura, 2) +
    ",\"humidity\":" + String(humedad, 2) +
    ",\"battery\":" + String(bateria, 2) + "}";
  int codigo_http = http.POST(json);
  Serial.printf("Google Sheets HTTP: %d\n", codigo_http);
  if (codigo_http > 0) {
    Serial.println(http.getString());
  }
  http.end();
}

void apagarPantalla() {
  tft.fillScreen(TFT_BLACK);
  tft.setBrightness(0);
  tft.sleep();
}

void dormir() {
  delay(2000);
  apagarPantalla();
  Serial.println("Entrando en deep sleep...");
  while (digitalRead(BOTON_RESET) == LOW) {
    delay(20);
  }
  esp_err_t resultado = esp_sleep_enable_ext0_wakeup(GPIO_NUM_35, 0);
  if (resultado != ESP_OK) {
    Serial.printf("Error al configurar despertar por boton: %d\n", resultado);
  }
  resultado = esp_sleep_enable_timer_wakeup(TIEMPO_SLEEP);
  if (resultado != ESP_OK) {
    Serial.printf("Error al configurar temporizador: %d\n", resultado);
  }
  esp_deep_sleep_start();
}

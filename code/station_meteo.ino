/*
 * Station meteo CYD - firmware principal
 *
 * Affiche sur l'ecran TFT :
 *  - Temperature, humidite, pression lues localement (DHT22 + BMP280)
 *  - Temperature, ressenti, description, vent depuis OpenWeatherMap
 *  - Tendance de pression calculee localement
 *
 * A renseigner avant de flasher :
 *  - WIFI_SSID, WIFI_PASSWORD
 *  - OWM_API_KEY (cle OpenWeatherMap)
 *  - OWM_CITY (ex. "Niort,FR")
 *
 * Cablage : voir MONTAGE.md
 * Librairies requises : TFT_eSPI, DHT, Adafruit_BMP280, ArduinoJson
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <TFT_eSPI.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>

// ---- CONFIGURATION ----
const char* WIFI_SSID     = "ton_ssid";
const char* WIFI_PASSWORD = "ton_mot_de_passe";
const char* OWM_API_KEY   = "ta_cle_openweathermap";
const char* OWM_CITY      = "Niort,FR";

#define DHT_PIN   27
#define DHT_TYPE  DHT22
// -----------------------

TFT_eSPI tft = TFT_eSPI();
DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;

// Couleurs palette retro (format RGB565)
#define C_BG       0x0008   // bleu nuit
#define C_WHITE    0xFFFF
#define C_YELLOW   0xFFE0
#define C_CYAN     0x07FF
#define C_ORANGE   0xFD20
#define C_GRAY     0x7BEF
#define C_RED      0xF800

struct WeatherData {
  float temp_ext;
  float feels_like;
  int   humidity_ext;
  float pressure_ext;
  String description;
  String icon_code;
  float wind_speed;
};

struct LocalData {
  float temp;
  float humidity;
  float pressure;
  float pressure_prev;  // pour calculer la tendance
};

WeatherData weather;
LocalData   local_data;
unsigned long last_owm_update = 0;
unsigned long last_sensor_read = 0;
const unsigned long OWM_INTERVAL    = 600000;  // 10 min
const unsigned long SENSOR_INTERVAL = 30000;   // 30 s

// Icone pixel art soleil 16x16 (0=transparent, 1=jaune)
const uint8_t ICON_SUNNY[16][16] = {
  {0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0},
  {0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0},
  {0,1,0,0,0,1,1,1,1,1,0,0,0,1,0,0},
  {0,0,1,0,1,1,1,1,1,1,1,0,1,0,0,0},
  {0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0},
  {0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
  {0,0,1,1,1,1,1,1,1,1,1,1,1,0,0,0},
  {0,0,1,1,1,1,1,1,1,1,1,1,1,0,0,0},
  {0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
  {0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0},
  {0,0,1,0,1,1,1,1,1,1,1,0,1,0,0,0},
  {0,1,0,0,0,1,1,1,1,1,0,0,0,1,0,0},
  {0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0},
  {0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0},
};

const uint16_t PALETTE[] = {
  C_BG,      // 0 transparent
  C_YELLOW,  // 1 jaune (soleil)
  C_WHITE,   // 2 blanc (nuage)
  C_GRAY,    // 3 gris (nuage sombre)
  0x5D1F,    // 4 bleu ciel
  C_ORANGE   // 5 orange
};

void drawIcon(const uint8_t icon[16][16], int x, int y, int scale = 2) {
  for (int row = 0; row < 16; row++) {
    for (int col = 0; col < 16; col++) {
      uint8_t idx = icon[row][col];
      if (idx == 0) continue;  // transparent
      tft.fillRect(x + col * scale, y + row * scale, scale, scale, PALETTE[idx]);
    }
  }
}

void drawUI() {
  tft.fillScreen(C_BG);

  // Barre du haut
  tft.setTextColor(C_WHITE, C_BG);
  tft.setTextSize(1);
  tft.setCursor(4, 6);
  tft.print("Station Meteo");
  tft.setCursor(220, 6);
  tft.print(OWM_CITY);
  tft.drawLine(0, 16, 320, 16, C_GRAY);

  // Colonne gauche, donnees locales
  tft.setTextColor(C_CYAN, C_BG);
  tft.setTextSize(1);
  tft.setCursor(4, 22);
  tft.print("LOCAL");

  tft.setTextColor(C_WHITE, C_BG);
  tft.setTextSize(2);
  tft.setCursor(4, 34);
  tft.print(local_data.temp, 1);
  tft.print((char)247);
  tft.print("C");

  tft.setTextSize(1);
  tft.setCursor(4, 58);
  tft.print("Humidite : ");
  tft.print((int)local_data.humidity);
  tft.print("%");

  tft.setCursor(4, 70);
  tft.print("Pression : ");
  tft.print((int)local_data.pressure);
  tft.print(" hPa");

  tft.setCursor(4, 82);
  tft.print("Tendance : ");
  float diff = local_data.pressure - local_data.pressure_prev;
  if (diff > 1.5)       { tft.setTextColor(C_CYAN, C_BG);   tft.print("hausse"); }
  else if (diff < -1.5) { tft.setTextColor(C_ORANGE, C_BG); tft.print("baisse"); }
  else                  { tft.setTextColor(C_GRAY, C_BG);   tft.print("stable"); }

  tft.drawLine(160, 17, 160, 200, C_GRAY);

  // Colonne droite, donnees OWM
  tft.setTextColor(C_YELLOW, C_BG);
  tft.setTextSize(1);
  tft.setCursor(164, 22);
  tft.print("EXTERIEUR");

  drawIcon(ICON_SUNNY, 164, 30);

  tft.setTextColor(C_WHITE, C_BG);
  tft.setTextSize(2);
  tft.setCursor(210, 40);
  tft.print(weather.temp_ext, 1);
  tft.print((char)247);
  tft.print("C");

  tft.setTextSize(1);
  tft.setCursor(164, 66);
  tft.print(weather.description);

  tft.setCursor(164, 78);
  tft.print("Ressenti : ");
  tft.print(weather.feels_like, 1);
  tft.print((char)247);
  tft.print("C");

  tft.setCursor(164, 90);
  tft.print("Vent : ");
  tft.print(weather.wind_speed, 1);
  tft.print(" m/s");

  tft.drawLine(0, 200, 320, 200, C_GRAY);
  tft.setTextColor(C_GRAY, C_BG);
  tft.setCursor(4, 206);
  tft.print("Maj OWM : ");
  tft.print(last_owm_update / 60000);
  tft.print(" min");
}

bool fetchOWM() {
  HTTPClient http;
  String url = "http://api.openweathermap.org/data/2.5/weather?q=";
  url += OWM_CITY;
  url += "&appid=";
  url += OWM_API_KEY;
  url += "&units=metric&lang=fr";

  http.begin(url);
  int code = http.GET();

  if (code != 200) {
    http.end();
    return false;
  }

  String payload = http.getString();
  http.end();

  StaticJsonDocument<2048> doc;
  DeserializationError err = deserializeJson(doc, payload);
  if (err) return false;

  weather.temp_ext     = doc["main"]["temp"];
  weather.feels_like   = doc["main"]["feels_like"];
  weather.humidity_ext = doc["main"]["humidity"];
  weather.pressure_ext = doc["main"]["pressure"];
  weather.wind_speed   = doc["wind"]["speed"];
  weather.description  = doc["weather"][0]["description"].as<String>();
  weather.icon_code    = doc["weather"][0]["icon"].as<String>();

  return true;
}

void readSensors() {
  local_data.pressure_prev = local_data.pressure;

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    local_data.humidity = h;
    local_data.temp     = t;
  }

  local_data.pressure = bmp.readPressure() / 100.0F;
}

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(C_BG);
  tft.setTextColor(C_WHITE, C_BG);
  tft.setCursor(60, 110);
  tft.setTextSize(2);
  tft.print("Connexion...");

  dht.begin();

  if (!bmp.begin(0x76)) {
    bmp.begin(0x77);  // adresse secondaire si 0x76 ne repond pas
  }
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                  Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16,
                  Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    attempts++;
  }

  readSensors();
  local_data.pressure_prev = local_data.pressure;
  fetchOWM();
  drawUI();
}

void loop() {
  unsigned long now = millis();

  if (now - last_sensor_read >= SENSOR_INTERVAL) {
    last_sensor_read = now;
    readSensors();
    drawUI();
  }

  if (now - last_owm_update >= OWM_INTERVAL) {
    last_owm_update = now;
    if (fetchOWM()) drawUI();
  }
}

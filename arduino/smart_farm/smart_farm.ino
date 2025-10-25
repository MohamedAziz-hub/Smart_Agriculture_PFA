#include <ESP8266WiFi.h>
#include <PubSubClient.h>        
       // MQTT local
#include <Adafruit_MQTT.h>              // Adafruit IO
#include <Adafruit_MQTT_Client.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// —— Broches ——
#define SOIL_MOISTURE_PIN      A0
#define RELAY_PIN              12   // D6

// —— Seuil ——
#define SOIL_MOISTURE_THRESHOLD 30  // %

/* —— Wi-Fi —— */
const char* WIFI_SSID     = "GLOBALNET_plus";
const char* WIFI_PASSWORD = "04071963";

/* —— MQTT local —— */
#define MQTT_SERVER           "192.168.1.7"
#define SOIL_MOISTURE_TOPIC   "sensor/soil_moisture"

/* —— Adafruit IO —— */
#define IO_SERVER    "io.adafruit.com"
#define IO_USERNAME  "mohamedaziz"
// Les noms de tes feeds dans Adafruit IO (ils sont sensibles à la casse)
#define IO_FEED_SOIL IO_USERNAME "/feeds/moist"
#define IO_FEED_PUMP IO_USERNAME "/feeds/pompe"

// —— Objets réseau & MQTT ——  
WiFiClient          wifiClient;
PubSubClient        mqttLocal(wifiClient);
Adafruit_MQTT_Client mqttIO(&wifiClient, IO_SERVER, 1883, IO_USERNAME, IO_KEY);

// —— Feeds Adafruit IO ——  
Adafruit_MQTT_Publish soilIO  = Adafruit_MQTT_Publish(&mqttIO, IO_FEED_SOIL);
Adafruit_MQTT_Publish pumpIO  = Adafruit_MQTT_Publish(&mqttIO, IO_FEED_PUMP);
// on s'abonne pour recevoir la commande « pompe »
Adafruit_MQTT_Subscribe pumpSub = Adafruit_MQTT_Subscribe(&mqttIO, IO_FEED_PUMP);

// —— Pour l’affichage et le timing ——  
LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long previousMillis = 0;
const long interval = 2000;

// —— Utils ——  
void connectWiFi() {
  Serial.print("Connecting to "); Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print('.');
  }
  Serial.println("\nWiFi connected: " + WiFi.localIP().toString());
}

void reconnectLocal() {
  while (!mqttLocal.connected()) {
    Serial.print("MQTT local… ");
    if (mqttLocal.connect("esp8266-local")) Serial.println("OK");
    else {
      Serial.print("failed rc="); Serial.println(mqttLocal.state());
      delay(5000);
    }
  }
}

void reconnectIO() {
  while (!mqttIO.connected()) {
    Serial.print("Adafruit IO… ");
    int ret = mqttIO.connect();
    if (ret == 0) {
      Serial.println("OK");
      // (ré)abonner au feed pompe
      mqttIO.subscribe(&pumpSub);
    } else {
      Serial.print("failed: "); Serial.println(mqttIO.connectErrorString(ret));
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);  // pompe OFF

  Wire.begin(4,5);
  lcd.init(); lcd.backlight();
  lcd.setCursor(0,0); lcd.print("Irrigation Init");

  connectWiFi();
  // MQTT local
  mqttLocal.setServer(MQTT_SERVER, 1883);
}

void loop() {
  // maintient des connexions
  if (!mqttLocal.connected()) reconnectLocal();
  mqttLocal.loop();
  if (!mqttIO.connected()) reconnectIO();
  mqttIO.processPackets(10);

  unsigned long now = millis();
  if (now - previousMillis < interval) return;
  previousMillis = now;

  // 1) lecture sol
  int raw = analogRead(SOIL_MOISTURE_PIN);
  int perc = map(raw, 0, 1023, 100, 0);
  perc = constrain(perc, 0, 100);
  Serial.printf("Soil Moisture: %d%%\n", perc);

  // 2) automatique selon seuil
  bool autoPumpOn = (perc < SOIL_MOISTURE_THRESHOLD);
  digitalWrite(RELAY_PIN, autoPumpOn ? LOW : HIGH);

  // 3) vérifie si on a reçu un ordre manuel via Adafruit IO
  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqttIO.readSubscription(50))) {
    if (subscription == &pumpSub) {
      String cmd = String((char*)pumpSub.lastread).substring(0,1);
      bool manualOn = (cmd == "1" || cmd == "O" || cmd == "o");
      Serial.print("Manual cmd: "); Serial.println(cmd);
      digitalWrite(RELAY_PIN, manualOn ? LOW : HIGH);
    }
  }

  // état final de la pompe
  bool pumpOn = (digitalRead(RELAY_PIN) == LOW);

  // 4) mise à jour écran
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.printf("Moist:%2d%%", perc);
  lcd.setCursor(0,1);
  lcd.print("Pump:"); lcd.print(pumpOn ? "ON " : "OFF");

  // 5) publication
  mqttLocal.publish(SOIL_MOISTURE_TOPIC, String(perc).c_str(), true);
  soilIO.publish(perc);
  pumpIO.publish(pumpOn);

  Serial.println("Published local & IO");
}

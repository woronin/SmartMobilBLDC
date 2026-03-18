#include "Config.h"
// параметры WiFi
#if not defined(AUTO_CONNECT)
// параметры WiFi
#if defined(LASER)
#define WIFI_SSID "mitinskaia2"
#define WIFI_PASSWORD "14rfvgd90"
#endif
#if defined(DIR620)
#define WIFI_SSID "DIR-620"
#define WIFI_PASSWORD "123454321"
#endif
#if defined(RedmiNote)
#define WIFI_SSID "Redmi Note 10S"
#define WIFI_PASSWORD "6ahf3ek3b5gd3jw"
#endif
const char* ssid = WIFI_SSID;     // Замените на имя вашей WiFi сети
const char* password = WIFI_PASSWORD; // Замените на пароль вашей WiFi сети
#endif

#include <Arduino.h>
#include <PubSubClient.h>
#if defined(ARDUINO_ARCH_ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
using WebServer = ESP8266WebServer;
#include <Ticker.h>

Ticker myTicker;
#elif defined(ARDUINO_ARCH_ESP32)
#include <WiFi.h>
#include <WebServer.h>
#endif
// Создаем объект веб-сервера
extern WebServer   server;
#if defined(AUTO_CONNECT)
#include <AutoConnectCore.h>
AutoConnect Portal(server);
#endif
// Defining the WiFi channel speeds up the connection:
#define WIFI_CHANNEL 6
#if defined(ARDUINO_ARCH_ESP8266)
#elif defined(ARDUINO_ARCH_ESP32)
const int ledChannel = 0;
const int resolution = 8;
const int freq = 5000;
const int ledPin = 2;  // GPIO2 (встроенный светодиод на многих платах)
#endif
// Номера выводов для цифровых входов
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
/**************************************************************************
 * Глобальные переменные
 *************************************************************************/
bool bChangeDirecthionLeft = true ;
bool bChangeDirecthionRight = false;
#include "SWITH/Motor.h"
Motor motor2(D1, D2);     // Пины 1-го мотора
Motor motor1(D5, D6);     // Пины 2-го мотора
#include "SWITH/Speed.h"
Speed speed2(D3);              // ШИМ 1-го мотора
Speed speed1(D7);              // ШИМ 2-го мотора
//#include "SWITH/MotorArduino.h"
//MotorArduino motorarduino(D1, D2, D3, D5, D6, D7);     // Пины 1-го мотора

void handleRoot();
void handleToggle();
String getStatesJSON();
void handleGetStates();
void toggleProgrammatically(int index);

extern bool buttonStates[7];
extern int btnIndex;

void setup(void) {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, true); // гасим LED
  // Запускаем таймер каждые 500ms
  void timerCallback();
  myTicker.attach_ms(20, timerCallback);
// создание связей объектов  
  speed1.pMotor = &motor1;
  motor1.pSpeed = &speed1;
  speed1.pStop = &buttonStates[4];
  motor1.pStop = &buttonStates[4];
  if (!bChangeDirecthionLeft) {
    speed1.pForw = &buttonStates[0];
    speed1.pBack = &buttonStates[1];
    motor1.pForw = &buttonStates[0];
    motor1.pBack = &buttonStates[1];
  }
  else {
    speed1.pForw = &buttonStates[1];
    speed1.pBack = &buttonStates[0];
    motor1.pForw = &buttonStates[1];
    motor1.pBack = &buttonStates[0];
  }

  speed2.pMotor = &motor2;
  motor2.pSpeed = &speed2;
  speed2.pStop = &buttonStates[4];
  motor2.pStop = &buttonStates[4];
  if (!bChangeDirecthionRight) {
    speed2.pForw = &buttonStates[2];
    speed2.pBack = &buttonStates[3];
    motor2.pForw = &buttonStates[2];
    motor2.pBack = &buttonStates[3];
  }
  else {
    speed2.pForw = &buttonStates[3];
    speed2.pBack = &buttonStates[2];
    motor2.pForw = &buttonStates[3];
    motor2.pBack = &buttonStates[2];
  }

  pinMode(D1, OUTPUT); 
  pinMode(D2, OUTPUT); 
  pinMode(D5, OUTPUT);                // разрешает работу LUX
  pinMode(D6, OUTPUT);

  Serial.begin(115200);
  Serial.println();
  Serial.println("Demo project FOR ESP8266-SmartMobil54321");

// Настройка маршрутов сервера
  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.on("/getStates", handleGetStates); // Новый endpoint
  server.begin();
#if defined(AUTO_CONNECT)
  if (!Portal.begin()) {
    Serial.print(".");
  }
#else  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
#endif  
  Serial.println("IP address: " + WiFi.localIP().toString());
  
  if (!MDNS.begin("esp8266")) {
    Serial.println("Error setting up MDNS responder!");
  }

}

extern bool bButtonClick;
void FSA()
{
  if (buttonStates[5]) {
    buttonStates[0] = true;
    buttonStates[2] = true;
  }
  if (buttonStates[6]) {
    buttonStates[1] = true;
    buttonStates[3] = true;
  }
  speed1.run();
  motor1.run();
  speed2.run();
  motor2.run();
  if (bButtonClick) {
    buttonStates[0] = false;
    buttonStates[1] = false;
    buttonStates[2] = false;
    buttonStates[3] = false;
    buttonStates[4] = false;
    buttonStates[5] = false;
    buttonStates[6] = false;
    bButtonClick = false;
#if defined(DEBUG_MSG)    
    Serial.printf("sero\n");
#endif    
  }
}

void loop(void) {
#if defined(AUTO_CONNECT)
  Portal.handleClient();
#else  
  server.handleClient();
#endif  
  MDNS.update();
#if defined(DEBUG_MSG)    
  // Пример программного изменения состояния (для демонстрации)
  static unsigned long lastChange = 0;
  if (millis() - lastChange > 10000) { // Каждые 10 секунд
    lastChange = millis();
//    toggleProgrammatically(0); // Переключаем первую кнопку
  }
#endif    
  FSA();
//  motorarduino.run();
}
// Функция, которая будет выполняться по таймеру
void timerCallback() 
{
  static unsigned long lastLED = 0;
  if (millis() - lastLED > 200) { // Каждые 200 мсек
    lastLED = millis();
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); // Мигаем LED
  }
//  digitalWrite(LED_BUILTIN, true); // Мигаем LED
  FSA();
#if defined(DEBUG_MSG)    
//  Serial.print("*");
#endif    
}

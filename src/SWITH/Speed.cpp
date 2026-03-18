#include <Arduino.h>
#include <PubSubClient.h>
#if defined(ARDUINO_ARCH_ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
using WebServer = ESP8266WebServer;
#elif defined(ARDUINO_ARCH_ESP32)
#include <WiFi.h>
//#include <WiFiClient.h>
#include <WebServer.h>
const int PIN_D1 = 14;
const int PIN_D2 = 12;
const int PIN_D3 = 23;
const int PIN_D5 = 22;
#endif

#include "Config.h"
#include "Speed.h"
#include "Motor.h"
Speed::Speed(int d5, String strNam):
  LFsaAppl(strNam)
{
// Настройка PWM
    pwmPin = d5;
#if defined(ARDUINO_ARCH_ESP8266)
    pinMode(pwmPin, OUTPUT);
    analogWriteRange(255);  // Устанавливаем диапазон ШИМ от 0 до 255
    analogWriteFreq(1000);  // Устанавливаем частоту ШИМ в 1 кГц
#elif defined(ARDUINO_ARCH_ESP32)
    ledcSetup(ledChannel, freq, resolution);
    ledcAttachPin(ledPin, ledChannel);
#endif
}

void Speed::run() { 
  if (pMotor && pStop && pForw && pBack)
    fsa();
  else 
    Serial.println("S:err_run");
}
extern bool buttonStates[5];
extern int btnIndex;
int Speed::x1() { return *pStop; };
int Speed::x2() { return *pForw; };
int Speed::x3() { return *pBack; };
int Speed::x4() { return buttonStates[btnIndex]; };
int Speed::x5() { return nCount>=6; };
int Speed::x6() { return false; };
void Speed::y1() { 
#if defined(DEBUG_MSG)    
  Serial.print("S:y1()"); 
#endif  
  if (nCount<6) { nCount++; } 
} 
void Speed::y2() { 
#if defined(DEBUG_MSG)    
  Serial.print("S:y2()"); 
#endif  
  if (nCount>-6) { nCount--; } 
}
void Speed::y3() { 
#if defined(DEBUG_MSG)    
  Serial.print("S:y3()"); 
#endif  
  nCount = 0; y5(); 
}
void Speed::y4() { 
#if defined(DEBUG_MSG)    
  Serial.print("S:y4()"); 
#endif  
} 
void Speed::y5() { 
    if (nCount<=6 && nCount >= -6) {
        int value;
        if (nCount == 0) { value = 0; }
        else if (nCount == 1 || nCount == -1) { value = 58; }
        else if (nCount == 2 || nCount == -2) { value = 65; }
        else if (nCount == 3 || nCount == -3) { value = 85; }
        else if (nCount == 4 || nCount == -4) { value = 100; }
        else if (nCount == 5 || nCount == -5) { value = 250; }
        else if (nCount == 6 || nCount == -6) { value = 255; }
        else { value = 255; }
    // задаем скорость
        #if defined(ARDUINO_ARCH_ESP8266)
        analogWrite(pwmPin, value);
        #elif defined(ARDUINO_ARCH_ESP32)
        ledcWrite(ledChannel, value);
        #endif
#if defined(DEBUG_MSG)    
        Serial.printf("S:y5():nCount(%d)", nCount); 
        Serial.print("New value: "); Serial.println(value);
#endif  
    }
} 
void Speed::y6() { 
#if defined(DEBUG_MSG)    
    Serial.printf("S:y6()"); 
#endif  
    if (x2()) { y1(); y5(); }   // вперед (+)
    if (x3()) { y2(); y5(); }   // назад (-)
}

void Speed::fsa() 
{
    if (nState==0) { y3(); nTmpState=1; } 
    if (nState==1 && !x1() && x4()) { y6(); }   // вперед-назад
    if (nState==1 && x1()&& x4()) { y3(); }     // стоп
    
    if (nTmpState != nState) {
        nState = nTmpState;
#if defined(DEBUG_MSG)    
        Serial.print("Speed(State):"); 
        Serial.println(FGetState());
#endif  
    }
}

String Speed::FGetState() {
    if (nState==0) return String("INIT");
    else if (nState==1) return String("1");
    else { return String("<--unknown State"); }
};

// Создаем объект веб-сервера
extern WebServer   server;
extern bool stopState;
extern Speed speed1;

void handleSlider() 
{
  if (!stopState) {
    if (server.hasArg("value")) {
      short int value = server.arg("value").toInt();
      #if defined(ARDUINO_ARCH_ESP8266)
  //    value = 255-value;
      analogWrite(speed1.pwmPin, value);
      #elif defined(ARDUINO_ARCH_ESP32)
      ledcWrite(ledChannel, value);
      #endif
#if defined(DEBUG_MSG)    
      Serial.print("New slider value: "); Serial.println(value);
#endif  
    }
    server.send(200, "text/plain", "OK");
  }
}

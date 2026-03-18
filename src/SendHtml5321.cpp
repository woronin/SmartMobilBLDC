#include "Config.h"
#include <Arduino.h>
#if defined(ARDUINO_ARCH_ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
ESP8266WebServer server;
#elif defined(ARDUINO_ARCH_ESP32)
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
WebServer server(80);
#endif
#if defined (AUTO_CONNECT)
  #include <AutoConnectCore.h>
#endif
/**************************************************************************
 * Глобальные переменные
 *************************************************************************/
String getStatesJSON();
bool bIfButtonClick = false;  // сигнал о нажатии кнопки (любой)

bool buttonStates[7] = {false, false, false, false, false, false, false};
const String buttonLabels[5] = {"1", "2", "1", "2", "СТОП"};

void toggleProgrammatically(int index) {
  if (index >= 0 && index < 7) {
    buttonStates[index] = !buttonStates[index];
    Serial.println("Programmatic toggle: Button " + buttonLabels[index] + 
                  " = " + (buttonStates[index] ? "ON" : "OFF"));
#if defined(DEBUG_MSG)    
    Serial.println("Programmatic toggle: Button " + buttonLabels[index] + 
                  " = " + (buttonStates[index] ? "ON" : "OFF"));
#endif
  }
}

void handleRoot() {
  String html = R"=====(
<!DOCTYPE html>
<html>
<head>
<meta http-equiv="Content-type" content="text/html; charset=utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<style>
  body {
    font-family: Arial;
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 20px;
  }
  table {
    border-collapse: collapse;
    margin-bottom: 20px;
    width: 100%;
    max-width: 600px;
  }
  td {
    padding: 4px;
    text-align: center;
    position: relative;
  }
  .button {
    border: none;
    color: white;
    padding: 20px;
    text-align: center;
    font-size: 18px;
    cursor: pointer;
    width: 100%;
    height: 90px;
    box-sizing: border-box;
    display: flex;
    align-items: center;
    justify-content: center;
  }
  .button-small {
    width: 100%;
  }
  .button-wide {
    width: 100%;
  }
  .button-on {
    background-color: #4CAF50;
  }
  .button-off {
    background-color: #2196F3;
  }
  h1 {
    margin-bottom: 30px;
    text-align: center;
  }
  .shape {
    position: absolute;
    width: 100%;
    height: 100%;
    top: 0;
    left: 0;
    pointer-events: none;
    display: flex;
    align-items: center;
    justify-content: center;
  }
  .triangle-up {
    width: 0;
    height: 0;
    border-left: 30px solid transparent;
    border-right: 30px solid transparent;
    border-bottom: 60px solid #4CAF50;
  }
  .triangle-down {
    width: 0;
    height: 0;
    border-left: 30px solid transparent;
    border-right: 30px solid transparent;
    border-top: 60px solid #4CAF50;
  }
  .square {
    width: 60px;
    height: 60px;
    background-color: rgba(255, 255, 255, 0.3);
  }
  .speed-control {
    display: flex;
    align-items: center;
    gap: 15px;
    margin-top: 20px;
  }
  .speed-label {
    font-size: 18px;
    font-weight: bold;
  }
  .radio-group {
    display: flex;
    gap: 10px;
  }
</style>
</head>
<body>
<h1>Smart mobil CAR
)=====";
#if defined (AUTO_CONNECT)
    html += AUTOCONNECT_LINK(BAR_24);
#endif
html += R"=====(</h1>
<table>
  <tr>
    <td>Левый мотор вперед</td>
    <td></td>
    <td>Правый мотор вперед</td>
  </tr>
  <tr>
    <td colspan="3">
      <div class="shape"><div class="triangle-up"></div></div>
      <button onclick="toggle(5)" class="button button-small %b0%">1</button>
    </td>
  </tr>
  <tr>
    <td>
      <div class="shape"><div class="triangle-up"></div></div>
      <button onclick="toggle(0)" class="button button-small %b0%">2</button>
    </td>
    <td rowspan="2">
      <div class="shape"><div class="square"></div></div>
      <button onclick="toggle(4)" class="button button-wide %b4%">СТОП</button>
    </td>
    <td>
      <div class="shape"><div class="triangle-up"></div></div>
      <button onclick="toggle(2)" class="button button-small %b2%">3</button>
    </td>
  </tr>
  <tr>
    <td>
      <div class="shape"><div class="triangle-down"></div></div>
      <button onclick="toggle(1)" class="button button-small %b1%">4</button>
    </td>
    <td>
      <div class="shape"><div class="triangle-down"></div></div>
      <button onclick="toggle(3)" class="button button-small %b3%">5</button>
    </td>
  </tr>
  <tr>
    <td colspan="3">
      <div class="shape"><div class="triangle-down"></div></div>
      <button onclick="toggle(6)" class="button button-small %b0%">1</button>
    </td>
  </tr>
</table>

<div class="speed-control">
  <span class="speed-label">Скорость</span>
  <div class="radio-group">
    <label><input type="radio" name="speed" value="1"> 1</label>
    <label><input type="radio" name="speed" value="2"> 2</label>
    <label><input type="radio" name="speed" value="3"> 3</label>
    <label><input type="radio" name="speed" value="4"> 4</label>
    <label><input type="radio" name="speed" value="5"> 5</label>
  </div>
</div>

<script>
let refreshInterval = setInterval(updateStates, 1000);

function updateStates() {
  fetch('/getStates')
    .then(response => response.json())
    .then(data => {
      for (let i = 0; i < 7; i++) {
        const btn = document.querySelector(`button[onclick="toggle(${i})"]`);
        if (btn) {
          btn.className = `button ${data[i] ? 'button-on' : 'button-off'} ${i === 4 ? 'button-wide' : 'button-small'}`;
        }
      }
    });
}

function toggle(btnIndex) {
  fetch('/toggle?btn=' + btnIndex).then(updateStates);
}
</script>
</body>
</html>)=====";

  for (int i = 0; i < 7; i++) {
    html.replace("%b" + String(i) + "%", buttonStates[i] ? "button-on" : "button-off");
  }
  server.send(200, "text/html", html);
}

int btnIndex;
bool bButtonClick = false;
void handleToggle() {
  if (server.hasArg("btn")) {
    btnIndex = server.arg("btn").toInt();
#if defined(DEBUG_MSG)    
    Serial.printf("btnIndex %d\n", btnIndex);
#endif  
    if (btnIndex >= 0 && btnIndex < 7) {
      buttonStates[btnIndex] = !buttonStates[btnIndex];
      bButtonClick = true;
    }
  }
  server.send(200, "application/json", getStatesJSON());
}

void handleGetStates() {
  server.send(200, "application/json", getStatesJSON());
}

String getStatesJSON() {
  String json = "[";
  for (int i = 0; i < 7; i++) {
    json += buttonStates[i] ? "true" : "false";
    if (i < 4) json += ",";
  }
  json += "]";
  return json;
}


#include "Config.h"
#include "MotorArduino.h"

MotorArduino::MotorArduino(int d1, int d2, int d3, int d5, int d6, int d7, String strNam):
  LFsaAppl(strNam)
{
  ENABLE_PIN = d1;
  DIR_PIN = d2;
  PWM_PIN = d3;
  ENABLE_PIN2 = d5;
  DIR_PIN2 = d6;
  PWM_PIN2 = d7;
    // Настраиваем пины на выход
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(PWM_PIN, OUTPUT);
  // Изначально мотор выключен
  digitalWrite(ENABLE_PIN, LOW);
  digitalWrite(DIR_PIN, LOW);
  analogWrite(PWM_PIN, 0);
 
  pinMode(ENABLE_PIN2, OUTPUT);
  pinMode(DIR_PIN2, OUTPUT);
  pinMode(PWM_PIN2, OUTPUT);
  
  // Изначально мотор выключен
  digitalWrite(ENABLE_PIN2, LOW);
  digitalWrite(DIR_PIN2, LOW);
  analogWrite(PWM_PIN2, 0);
  nState = INIT;
}

void MotorArduino::run() { 
  digitalWrite(DIR_PIN, HIGH);
  // Включаем мотор
  digitalWrite(ENABLE_PIN, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN, 150);
  // Ждем 2 секунды
    Serial.println("morot1 =  1,1,110");
  delay(3000);
  
  // Увеличиваем скорость до 100% (1023 - максимальное значение)
  analogWrite(PWM_PIN, 255);
  // Ждем еще 2 секунды
    Serial.println("morot1 =  1,1,255");
  delay(5000);
  
  // Останавливаем мотор
  digitalWrite(ENABLE_PIN, LOW);
  analogWrite(PWM_PIN, 0);
  // Ждем 5 секунд
    Serial.println("morot1 =  0,1,255");
  delay(5000);
  
  // Вращение в обратную сторону на 50% мощности
  // Устанавливаем направление назад
  digitalWrite(DIR_PIN, LOW);
  // Включаем мотор
  digitalWrite(ENABLE_PIN, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN, 110);
  // Ждем 2 секунды
    Serial.println("morot1 =  1,0,110");
  delay(3000);

  // Вращение в обратную сторону на 50% мощности
  // Устанавливаем направление назад
  digitalWrite(DIR_PIN, LOW);
  // Включаем мотор
  digitalWrite(ENABLE_PIN, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN, 255);
  // Ждем 2 секунды
    Serial.println("morot1 =  1,0,255");
  delay(3000);
  
  // Останавливаем мотор
  digitalWrite(ENABLE_PIN, LOW);
  analogWrite(PWM_PIN, 0);
  // Ждем 5 секунд перед повторением цикла
    Serial.println("morot1 =  0,0,255");
  delay(10000);

/////////////////////// motor 2
  
  // Устанавливаем направление вперед
  digitalWrite(DIR_PIN2, HIGH);
  // Включаем мотор
  digitalWrite(ENABLE_PIN2, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN2, 150);
  // Ждем 2 секунды
    Serial.println("morot2 =  1,1,110");
  delay(3000);
  
  // Увеличиваем скорость до 100% (1023 - максимальное значение)
  analogWrite(PWM_PIN2, 255);
  // Ждем еще 2 секунды
    Serial.println("morot2 =  1,1,255");
  delay(5000);
  
  // Останавливаем мотор
  digitalWrite(ENABLE_PIN2, LOW);
  analogWrite(PWM_PIN2, 0);
  // Ждем 5 секунд
    Serial.println("morot2 =  0,1,255");
  delay(5000);
  
  // Вращение в обратную сторону на 50% мощности
  // Устанавливаем направление назад
  digitalWrite(DIR_PIN2, LOW);
  // Включаем мотор
  digitalWrite(ENABLE_PIN2, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN2, 110);
  // Ждем 2 секунды
    Serial.println("morot2 =  1,0,110");
  delay(3000);

  // Вращение в обратную сторону на 50% мощности
  // Устанавливаем направление назад
  digitalWrite(DIR_PIN2, LOW);
  // Включаем мотор
  digitalWrite(ENABLE_PIN2, HIGH);
  // Устанавливаем скорость 50%
  analogWrite(PWM_PIN2, 255);
  // Ждем 2 секунды
    Serial.println("morot2 =  1,0,255");
  delay(3000);
  
  // Останавливаем мотор
  digitalWrite(ENABLE_PIN2, LOW);
  analogWrite(PWM_PIN2, 0);
  // Ждем 5 секунд перед повторением цикла
    Serial.println("morot2 =  0,0,255");
  delay(10000);
//    fsa(); 
}

String MotorArduino::FGetState() {
    if (nState==0) return String("START");
    else if (nState==1) return String("STOPPED");
    else if (nState==2) return String("FORWARD");
    else if (nState==3) return String("BACKWARD");
    else if (nState==4) return String("INIT");
    else if (nState==5) return String("D1");
    else if (nState==6) return String("D2");
    else if (nState==7) return String("D3");
    else { return String("<--unknown State"); }
};

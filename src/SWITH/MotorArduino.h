#ifndef MOTORARDUINO_H
#define MOTORARDUINO_H
#include "Config.h"
#include "LFsaAppl.h"
class MotorArduino:public LFsaAppl 
{
    enum MovementState { START, STOPPED, FORWARD, BACKWARD, INIT, D1, D2, D3 };
public:
  // Управляющие пины
  int ENABLE_PIN;
  int DIR_PIN;
  int PWM_PIN;
  int ENABLE_PIN2;
  int DIR_PIN2;
  int PWM_PIN2;

  MotorArduino(int d1, int d2, int d3, int d5, int d6, int d7, String strNam = "MotorArduino");
  ~MotorArduino() {};
  void run();
  void fsa();
  String FGetState();
};
#endif
#ifndef MOTOR_H
#define MOTOR_H
#include "Config.h"
#include "LFsaAppl.h"
class Speed;
class Motor:public LFsaAppl 
{
    enum DirectionState { DS_UNKNOWN, DS_FORWARD, DS_BACKWARD };
    enum MovementState { START, STOPPED, FORWARD, BACKWARD, INIT, D1, D2, D3 };

public:
  Speed *pSpeed{nullptr};
  // Управляющие пины
  int PIN_D1;
  int PIN_D2;
  
  void goForward();
  void goBackward();
  void goStop();
  Motor(int D1, int D2, String strNam = "Motor");
  ~Motor() {};
  void run();
  void fsa();
  String FGetState();

  bool *pStop{nullptr};
  bool *pForw{nullptr};
  bool *pBack{nullptr};

protected:
    int x1(); int x2(); int x3(); int x4(); int x5(); int x6(); int x7(); int x8(); 
    void y1(); void y2(); void y3(); void y4(); void y5(); void y6();

    DirectionState directState{DS_FORWARD};
};
#endif
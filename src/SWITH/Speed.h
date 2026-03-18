#ifndef SPEED_H
#define SPEED_H
#include "Config.h"
#include "LFsaAppl.h"

class Motor;
class Speed:public LFsaAppl 
{
public:
    bool *pStop{nullptr};
    bool *pForw{nullptr};
    bool *pBack{nullptr};
//    int PIN_D5;      // ШИМ (скорость)
    int pwmPin{0};
   Speed(int d5, String strNam = "Motor");
    ~Speed() {};
    void run();
    void fsa();
    String FGetState();
    Motor *pMotor{nullptr};
    int nCount{0};
protected:
    int x1(); int x2(); int x3(); int x4(); int x5(); int x6(); 
    void y1(); void y2(); void y3(); void y4(); void y5(); void y6();
};
#endif
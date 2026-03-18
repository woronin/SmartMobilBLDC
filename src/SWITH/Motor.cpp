#include "Config.h"
#include "Motor.h"
#include "Speed.h"

extern bool buttonStates[5];

Motor::Motor(int d1, int d2, String strNam):
  LFsaAppl(strNam)
{
  PIN_D1 = d1;
  PIN_D2 = d2;
  pinMode(PIN_D1, OUTPUT);
  pinMode(PIN_D2, OUTPUT);
  y3();
  nState = INIT;
}

void Motor::run() { 
  if (pSpeed && pStop && pForw && pBack)
    fsa();
  else 
    Serial.println("M:err_run");
}

extern bool buttonStates[5];
int Motor::x1() { return *pStop; };
int Motor::x2() { return *pForw; };
int Motor::x3() { return *pBack; };
int Motor::x4() { return directState == DS_FORWARD; };
int Motor::x5() { return directState == DS_BACKWARD; };
int Motor::x6() { return directState == DS_UNKNOWN; };
int Motor::x7() { return pSpeed->nCount > 0; };
int Motor::x8() { return pSpeed->nCount < 0;; };
void Motor::y1() {
#if defined(DEBUG_MSG)    
  Serial.print("M:y1()"); 
#endif  
  goForward(); 
} 
void Motor::y2() { 
#if defined(DEBUG_MSG)    
  Serial.print("M:y2()"); 
#endif  
  goBackward(); 
}
void Motor::y3() { 
#if defined(DEBUG_MSG)    
  Serial.print("M:y3()"); 
#endif  
  goStop(); 
}
void Motor::y4() { Serial.print("M:y4()"); } 
void Motor::y5() { Serial.print("M:y5()"); } 
void Motor::y6() { Serial.print("M:y6()"); }

void Motor::goForward() {
  digitalWrite(PIN_D1, HIGH);
  digitalWrite(PIN_D2, LOW);
#if defined(DEBUG_MSG)    
  Serial.print("goBackward");
#endif  
}

void Motor::goBackward() {
  digitalWrite(PIN_D1, HIGH);
  digitalWrite(PIN_D2, HIGH);
#if defined(DEBUG_MSG)    
  Serial.print("goBackward");
#endif  
}

void Motor::goStop() { digitalWrite(PIN_D1, LOW);   
#if defined(DEBUG_MSG)    
  Serial.print("goStop"); 
#endif  
}

void Motor::fsa() 
{
  static unsigned long lastDelay = 0;
  if (nState==INIT) { y3(); nTmpState=STOPPED;   directState = DS_FORWARD; } 
// STOPPED
if (nState==STOPPED && x2()&& x4()) { y1(); nTmpState=FORWARD; } 
if (nState==STOPPED && x2()&& !x4()) { y1(); directState = DS_FORWARD; nTmpState=FORWARD; } 
if (nState==STOPPED && x3()&& x5()) { y2(); nTmpState=BACKWARD; } 
if (nState==STOPPED && x3()&& !x5()) { y2(); directState = DS_BACKWARD; nTmpState=BACKWARD; } 
// FORWARD
  if (nState==FORWARD && x1()) { y3(); lastDelay = millis(); nTmpState=D3; } 
  if (nState==FORWARD && x3() && x8()) { 
#if defined(DEBUG_MSG)    
    Serial.printf("*nCount=%d", pSpeed->nCount);
#endif  
    y3(); lastDelay = millis(); nTmpState=D1; 
  } 
//
  if (nState==D1) { 
    if ((millis() - lastDelay) >= 900) { y2(); nTmpState=BACKWARD; }
  } 
// BACKWARD
  if (nState==BACKWARD && x1()) { y3(); lastDelay = millis(); nTmpState=D3; } 
  if (nState==BACKWARD && x2() && x7()) { y3(); lastDelay = millis(); nTmpState=D2; } 
  if (nState==D2) { 
    if ((millis() - lastDelay) >= 900) { y1(); nTmpState=FORWARD; }
  } 
  if (nState==D3) { 
    if ((millis() - lastDelay) >= 1000) { nTmpState=STOPPED; }
  }

  if (nTmpState != nState) { nState = nTmpState;
#if defined(DEBUG_MSG)    
    Serial.print("Motor(State): "); 
    Serial.println(FGetState());
#endif  
  }
}

String Motor::FGetState() {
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

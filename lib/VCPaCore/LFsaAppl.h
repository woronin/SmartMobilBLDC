#ifndef LFSAAPPL_H
#define LFSAAPPL_H
#include <Arduino.h>
class LFsaAppl {
public:
    void go();
    void virtual run();
    LFsaAppl(String StrNam);
    virtual ~LFsaAppl() {};    
    int nState{0};
    virtual String FGetState() { return String(nState); }
protected:    
    int nTmpState{0};
    String StrName;
};
#endif // LFSAAPPL_H

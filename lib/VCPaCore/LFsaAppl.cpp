#include "LFsaAppl.h"
LFsaAppl::LFsaAppl(String StrNam) 
{
    StrName = StrNam;
    nState = nTmpState = 0;
}

void LFsaAppl::go() {
    run();
}

void LFsaAppl::run() {
}
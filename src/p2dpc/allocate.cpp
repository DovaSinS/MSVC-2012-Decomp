#include "pool.h"

struct callStubInfo {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
    int pad34;
    int f38, f3c, f40, f44, f48, f4c, f50, f54, f58;
    int f5c;
    int f60;
    int pad64, pad68, pad6c, pad70;
    int f74, f78, f7c, f80, f84, f88, f8c;
};

template <int N, class T> T* __fastcall Allocate();

// @ 0x102267e0 exact
template <> callStubInfo* __fastcall Allocate<0, callStubInfo>()
{
    callStubInfo *p = (callStubInfo *)getmem(0, sizeof(callStubInfo));
    if (p) {
        p->f4 = 0;
        p->f0 = 0;
        p->f8 = 0; p->fc = 0; p->f10 = 0; p->f14 = 0;
        p->f18 = 0; p->f1c = 0; p->f20 = 0; p->f24 = 0;
        p->f28 = 0; p->f2c = 0; p->f30 = 0;
        p->f38 = 0; p->f3c = 0; p->f40 = 0; p->f44 = 0;
        p->f48 = 0; p->f4c = 0; p->f50 = 0; p->f54 = 0;
        p->f58 = 0; p->f5c = 1; p->f60 = 0;
        p->f74 = 0; p->f78 = 0; p->f7c = 0; p->f80 = 0;
        p->f84 = 0; p->f88 = 0; p->f8c = 0;
        return p;
    }
    return 0;
}

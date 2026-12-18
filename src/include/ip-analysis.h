// Whole-program pointer analysis state (ip-analysis.obj).
#pragma once

struct tagBV;

enum tagMEMPOOL {
    MPOOL_WPA = 0x1e,
};

struct tagBV {
    void *field_0;
    unsigned char pool;                             // +4
};

struct _WPAANALYSIS {
    tagBV *bv;                                      // +0
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
char *__fastcall getmem(unsigned int pool, unsigned int size);

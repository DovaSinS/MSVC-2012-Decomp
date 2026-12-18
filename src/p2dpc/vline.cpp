#include "p2dpc.h"

struct tagFILELIST {
    int pad[2];
    int filename;   // 0x8
    int zero;       // 0xc
};

unsigned long __fastcall LinSetFilename(tagFILELIST *);
unsigned long __fastcall LinSetLinenum(unsigned long);

int __fastcall sub_102342d0();

extern "C" int __tls_index;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dccc;

// @ 0x10236ef0 open schedule: TLS reads are ordered fs:[0x2c] then __tls_index in the original, reversed here; the limit compare also uses a register constant.
void __fastcall SetVLineToDPCallSite()
{
    void *mod = (void *)sub_102342d0();
    unsigned short *name = ((callStubInfo *)mod)->GetModuleName();
    tagFILELIST fl;
    fl.filename = (int)name;
    fl.zero = 0;
    LinSetFilename(&fl);
    unsigned long line = LinSetLinenum((unsigned long)*(int *)((char *)sub_102342d0() + 8));
    tls_dcb0 = line;
    unsigned long delta = line - tls_dccc;
    unsigned long limit = 0xffff;
    if (delta <= limit)
        tls_dcbc = (unsigned short)delta;
}

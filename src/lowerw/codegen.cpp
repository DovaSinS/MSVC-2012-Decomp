// WvmCodegen drives the lowering passes over one function.
#include "fleet/lowerw_s007.h"

struct tagFUNC {
    void *sym;                  // +0
    char pad_4[0xe0];
    unsigned flags_e4;          // +0xe4
    unsigned char flags_e6;     // +0xe6
};

enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_F = 0xf };
enum FG_MERGE_ENUM { FG_MERGE_NONE = 0 };

extern "C" void __fastcall WvmFuncInit(tagFUNC *);
extern "C" void __fastcall MSILLower(tagFUNC *);
extern "C" void __fastcall WvmCanon(tagFUNC *);
extern "C" void __fastcall WvmTypeTmps(tagFUNC *);
extern "C" void __fastcall WvmLower(tagFUNC *);
extern "C" void __fastcall FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
extern "C" void __fastcall WvmLowerSwitches(tagFUNC *);
extern "C" void __fastcall WvmCalculateStackLevels(tagFUNC *);
extern "C" void __fastcall WvmEliminateTmps(tagFUNC *);
extern "C" void __fastcall WvmStackAlloc(tagFUNC *);
extern "C" void __fastcall EncEmitFunc(tagFUNC *);
extern "C" void __fastcall WvmFinLowerExcept(tagFUNC *);
extern "C" void __fastcall WvmStackAllocByRefReturnValues(tagFUNC *);
extern "C" unsigned char __fastcall WvmFuncReturnsByRef(void *);
extern "C" void __cdecl ExitPass(int);
extern "C" void __fastcall freemem(tagMEMPOOL);

extern "C" int MSILLowered, AbortInProgress, FWvmSafe;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dd28;
extern __declspec(thread) unsigned char tls_1243c;
extern __declspec(thread) void *tls_850;

// @ 0x100ef6e0 open regalloc: the original keeps func in ESI, the TLS base in EDI and tls_index in EBX; its early
// TLS stores use `and [mem],0` and the later ones reuse EBX once it is zero. Plain source keeps func in EDI, hoists
// the TLS base into ESI and materialises a zero register, so every store is `mov [mem],reg`.
void __fastcall WvmCodegen(tagFUNC *func)
{
    WvmFuncInit(func);
    if (MSILLowered)
        MSILLower(func);
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    WvmCanon(func);
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    WvmTypeTmps(func);
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    WvmLower(func);
    tls_dcbc = 0;
    tls_dd28 = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    if (!(func->flags_e6 & 1)) {
        FgDoLateFlowOpts(func, FG_MERGE_NONE);
        tls_dcbc = 0;
    }
    if (tls_1243c) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        WvmLowerSwitches(func);
        tls_dcbc = 0;
    }
    if (FWvmSafe) {
        if (!(((unsigned char *)tls_850)[0x388] & 4)) {
            if (WvmFuncReturnsByRef(*(void **)func)) {
                if (AbortInProgress)
                    ExitPass(0x80);
                tls_dcbc = 0;
                WvmStackAllocByRefReturnValues(func);
                tls_dcbc = 0;
            }
        }
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    WvmCalculateStackLevels(func);
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    WvmEliminateTmps(func);
    tls_dcbc = 0;
    if (!(func->flags_e4 & 0x4e00000)) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        WvmStackAlloc(func);
        tls_dcbc = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    EncEmitFunc(func);
    tls_dcbc = 0;
    freemem(MEMPOOL_F);
    freemem(MEMPOOL_8);
}

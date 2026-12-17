#include "p2dpc.h"

struct tagFUNC;
extern "C" {
    __declspec(dllimport) long __stdcall CoCreateGuid(void *);
}
void __fastcall freemem(unsigned pool);
void __fastcall sub_1022c6f0(tagFUNC *, const char *);
void *__fastcall sub_102342d0();

struct LocalEmitter {
    char pad[0x18];
    DPCCodeEmitter::TextBuffer buf;
    void __thiscall CollectControlFlowInformation();
    void __thiscall GenFuncHeader();
    void __thiscall GenFunc();
};

// @ 0x1022d130 open regalloc: original aligns the stack and keeps this in esi; this build uses a different frame layout.
void __fastcall EmitHLSL(tagFUNC *func)
{
    void *guidStorage = (void *)((char *)sub_102342d0() + 0x64);
    CoCreateGuid(guidStorage);
    LocalEmitter emitter;
    {
        DPCCodeEmitter *e = (DPCCodeEmitter *)&emitter;
        (void)e;
    }
    emitter.CollectControlFlowInformation();
    emitter.GenFuncHeader();
    emitter.GenFunc();
    const char *text = emitter.buf.GetCString();
    sub_1022c6f0(func, text);
    freemem(8);
}

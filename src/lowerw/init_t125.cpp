// One-time initialization of the lowerer.
#include "fleet/lowerw_s007.h"

struct tagSYMBOL;
struct InitMod {
    InitMod *next_0;
    void *field_4;
    char pad[0x390];
    unsigned char flags_398;
};

struct InitTlsState {
    char pad[0x854];
    void *field_854;
};
extern "C" __declspec(thread) InitTlsState tls_0;

void __fastcall WvmSetReferenceOpcodes();
void __fastcall WvmCreateIndirCallSymbol();
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *__fastcall seginit(tagSYMBOL *);

extern "C" InitMod *ModListHead;
extern "C" int FWvmAmbientManaged;
extern "C" unsigned long WvmFuncPtrRelocsKey;
extern "C" int FWvmMbRequiresIndir;
extern "C" const char g_1001661c[];
extern "C" char g_1001ac30[];

// @ 0x10197400 open layout: the compiler moves the rare module-list blocks after the return, and the
// direct TLS access (fs:[0x2c] then __tls_index) cannot be written with __declspec(thread).
void __fastcall WvmInit()
{
    WvmSetReferenceOpcodes();

    bool needIndirect = false;
    InitMod *mod = ModListHead;
    if (mod) {
        tls_0.field_854 = mod->field_4;
        if (mod->flags_398 & 2)
            needIndirect = true;
        else if (mod->next_0)
            needIndirect = true;
    }
    if (!needIndirect && !FWvmAmbientManaged)
        return;

    WvmCreateIndirCallSymbol();
    unsigned long key = newkey();
    WvmFuncPtrRelocsKey = key;
    tagSYMBOL *seg = newseg(g_1001661c, g_1001ac30, key, 0x18, 1);
    seginit(seg);
    *(unsigned char *)((char *)seg + 0x43) = 4;
    FWvmMbRequiresIndir = 0;
}

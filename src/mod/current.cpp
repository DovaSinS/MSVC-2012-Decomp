#include "mod.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> LtcgModule;
extern __declspec(thread) void *tls_854;
extern "C" const unsigned short g_10028ab0[];
void assert(const unsigned short *, int);
void LtcgStartFunction(tagSYMBOL *);
void ModSetModuleFlags(tagMOD *);

// @ 0x10095c90 exact
void ModStartFunction(tagSYMBOL *sym)
{
    tls_850 = sym->module;
    tls_854 = tls_850->field_4;
    if (Ltcg.value)
        LtcgStartFunction(sym);
}

// @ 0x100f7820 forced 0,2/1
void ModSaveLtcgModule()
{
    if (LtcgModule.value)
        assert(g_10028ab0, 0xf7);
    else {
        LtcgModule.value = (tagMOD *)getmem(0, sizeof(tagMOD));
        ModSetModuleFlags(LtcgModule.value);
    }
}

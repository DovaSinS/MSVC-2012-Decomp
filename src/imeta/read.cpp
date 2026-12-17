// build: ltcg
#include "imeta_scope.h"

// @ 0x101ef5f0 exact
void __fastcall IMetaExeReadFinish(tagCILMETASCOPE *scope)
{
    IMetaUnknown *p;
    p = scope->field_18; if (p) { p->Release(); scope->field_18 = 0; }
    p = scope->field_1c; if (p) { p->Release(); scope->field_1c = 0; }
    p = scope->field_28; if (p) { p->Release(); scope->field_28 = 0; }
    p = scope->field_20; if (p) { p->Release(); scope->field_20 = 0; }
    p = scope->field_24; if (p) { p->Release(); scope->field_24 = 0; }
    CoUninitialize();
}

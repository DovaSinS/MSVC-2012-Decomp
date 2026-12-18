// IEEE semantics of a call.
#include "fleet/tuple_s045.h"

extern int g_103e5f30;              // CGnodes
extern __declspec(thread) int tls_dd00;

#pragma pack(push, 1)
struct BottomUpInformation {
    bool __thiscall get_hasNoIEEE();
};
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
    int after;
};
struct tagSYMBOL {
    unsigned char pad[0x34];
    unsigned char field_34;
    unsigned char pad2[0x3b - 0x35];
    int field_3b;
    unsigned char pad3[0x58 - 0x3f];
    CallGraphNodeData *field_58;
};
#pragma pack(pop)

// @ 0x101e7350 open other: two codegen choices differ -- the original uses `lea ecx,[ecx+0x50]` to reach the BottomUpInformation member while this compiler uses `add ecx,0x50`, and it emits two separate return blocks (`xor eax,eax; ret` and `xor eax,eax; inc eax; ret`) while this compiler merges them into `sete cl; mov eax,ecx`. No /O or ltcg setting changed either.
int __fastcall Tuple::CallHasIEEE(Tuple *t)
{
    if (g_103e5f30 == 0 || tls_dd00 != 0)
        return 1;
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (!sym || sym->field_34 != 4)
        return 1;
    if (!(sym->field_3b & 0x8000))
        return 1;
    if (sym->field_58->bui.get_hasNoIEEE())
        return 0;
    return 1;
}

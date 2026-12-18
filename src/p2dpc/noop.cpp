#include "fleet/p2dpc_s016.h"

extern "C" void *__fastcall sub_102342d0();

struct GlobalGetter {
    char pad[0x8c];
    void *field_8c;
};

struct Sym { char pad[0xc]; unsigned int f0c; };

// @ 0x10227c70 open regalloc: the original uses esi/edi across the whole body; the build adds push ebx and pushes edi late
template <int N>
int DPCCodeEmitter::GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                            BASE_TYPE_ID_TYPE type, unsigned int c)
{
    int r = 0;
    GlobalGetter *g = (GlobalGetter *)sub_102342d0();
    void *p = g->field_8c;
    unsigned int eq = *(unsigned int *)((char *)p + 0x38);
    if (a != eq) {
        if (a > *(unsigned int *)((char *)this + 0xd8)) {
            Sym *s = *(Sym **)((char *)t + 0x20);
            unsigned sa = GetSymHLSLSize(s);
            unsigned ta = GetTupHLSLSize(t);
            if (sa < ta) r = 1;
        } else if (*(unsigned int *)t != 0 && *(unsigned int *)((char *)t + 4) == 0) {
            r = 0;
        } else {
            r = 1;
        }
    }
    return r;
}

template int DPCCodeEmitter::GenNoOp<1>(unsigned int, const ptrInfo &, Tuple *, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);

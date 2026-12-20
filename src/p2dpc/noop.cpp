#include "fleet/p2dpc_s016.h"

extern "C" void *__fastcall sub_102342d0();

struct GlobalGetter {
    char pad[0x8c];
    void *field_8c;
};

struct Sym { char pad[0xc]; unsigned int f0c; };

// @ 0x10227c70 open 97% schedule: logic read off the targets (pass 9: equal -> 1; the sizes come from pi and t); left the load of &pi, hoisted above the branch here and repeated in each branch in the original
template <int N>
int DPCCodeEmitter::GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                            BASE_TYPE_ID_TYPE type, unsigned int c)
{
    int r = 0;
    GlobalGetter *g = (GlobalGetter *)sub_102342d0();
    void *p = g->field_8c;
    unsigned int eq = *(unsigned int *)((char *)p + 0x38);
    const unsigned int *info = (const unsigned int *)&pi;
    if (a == eq) {
        r = 1;
    } else if (a <= *(unsigned int *)((char *)this + 0xd8)) {
        if (!info[0] || !info[1])
            r = 1;
    } else {
        Sym *s = *(Sym **)((char *)&pi + 0x20);
        unsigned sa = GetSymHLSLSize(s);
        unsigned ta = GetTupHLSLSize(t);
        if (sa < ta)
            r = 1;
    }
    return r;
}

template int DPCCodeEmitter::GenNoOp<1>(unsigned int, const ptrInfo &, Tuple *, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);

// Lowering a function exit.
#include "fleet/lowerw_s007.h"

extern "C" void __fastcall WvmMoveTuple(Tuple *);
extern "C" int __fastcall WvmFuncReturnsByRef(tagFUNC *);
extern "C" Tuple *__fastcall WvmMakeReturn(unsigned, Tuple *);
extern "C" void __fastcall p2type(unsigned, void *);
extern "C" Tuple *__fastcall MakeTmpVar(Tuple *);
extern "C" Tuple *__fastcall WvmPromoteStructTemp(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(unsigned, Tuple *);
extern "C" Tuple *__fastcall MscHasStructParam(void *, unsigned);
extern "C" Tuple *__fastcall MakeIntConst(void *, int, int);
extern "C" Tuple *__fastcall MakeFloatConst(void *, void *);
extern "C" Tuple *__fastcall WvmMakeUnary(unsigned, Tuple *);
extern "C" int tls_index;
extern "C" __declspec(thread) unsigned char tls_dcec;

extern "C" void *g_103f99c4, *g_103fa120, *g_103fa10c, *g_103fa108, *g_103fa124, *g_103fa128;

// @ 0x101819c0 open layout: almost all of this function lives in the profile's cold area, with branches
// rejoining the hot path; the direct TLS read and the stack alignment differ from __declspec(thread) source.
void __fastcall WvmLoExit(tagFUNC *func, Tuple *t)
{
    if (!tls_dcec) {
        Tuple *src = *(Tuple **)((char *)t + 0x18);
        if (src->opcode == 0x528) {
            WvmMoveTuple(t);
            return;
        }
    }

    if (WvmFuncReturnsByRef(func)) {
        Tuple *src = *(Tuple **)((char *)t + 0x18);
        unsigned op = src->opcode;
        if (op == 0x545)
            src = (Tuple *)*(void **)((char *)src + 0x10);
        else if (op == 0x546 || op == 0x547)
            ;
        else
            return;
        WvmMakeReturn(0x621, src);
        return;
    }

    if (*(unsigned char *)((char *)func + 0xe6) & 1) {
        Tuple *src = *(Tuple **)((char *)t + 0x18);
        unsigned op = src->opcode;
        if (op == 0x545) {
            WvmMakeReturn(0x621, src);
            return;
        }
        if (op == 0x546 || op == 0x547) {
            Tuple *v = (Tuple *)*(void **)((char *)src + 0x10);
            WvmMakeReturn(0x603, v);
            return;
        }
        return;
    }

    tagFUNC *f = *(tagFUNC **)func;
    unsigned base = *(unsigned *)((char *)f + 0x3b) & 0x1f;
    if (base == 7) {
        Tuple *v = (Tuple *)g_103f99c4;
        WvmMakeReturn(0x621, v);
        return;
    }

    if (base == 6) {
        unsigned arg = *(unsigned *)((char *)f + 0x44);
        void *type = 0;
        p2type(arg, &type);
        Tuple *tmp = MakeTmpVar((Tuple *)type);
        unsigned bt = *(unsigned *)type >> 12;
        if (bt == 6 || (bt == 7 && !*(unsigned *)((char *)tmp + 0x24) && *(void **)((char *)f + 0x54))) {
            *(void **)((char *)tmp + 0x24) = *(void **)((char *)f + 0x54);
            WvmPromoteStructTemp(tmp, (Tuple *)*(void **)((char *)f + 0x54));
            WvmMakeReturn(0x5c8, tmp);
            return;
        }
    }

    if (base == 0xc) {
        WvmMakeInstr(0x603, (Tuple *)g_103fa120);
        WvmMakeReturn(0x603, (Tuple *)g_103fa120);
        return;
    }
    if (base == 0xe)
        return;

    unsigned arg = *(unsigned *)((char *)f + 0x44);
    void *type = 0;
    p2type(arg, &type);
    if (!MscHasStructParam(type, 0)) {
        unsigned v = *(unsigned *)g_103fa10c;
        if (v <= 0x2004 && v != 0x1002 && v != 0x1004 && v != 0x1008) {
            MakeIntConst((void *)g_103fa10c, 0, 0);
            WvmMakeReturn(0x5f2, (Tuple *)g_103fa10c);
        } else if (v == 0x1008 || v == 0x2008) {
            WvmMakeUnary(0x5f3, (Tuple *)g_103fa128);
        } else if (v == 0x2004) {
            MakeFloatConst((void *)g_103fa124, (void *)0);
            WvmMakeReturn(0x5f5, (Tuple *)g_103fa124);
        } else {
            MakeFloatConst((void *)g_103fa108, (void *)0);
            WvmMakeReturn(0x5f4, (Tuple *)g_103fa108);
        }
    }
    return;
}

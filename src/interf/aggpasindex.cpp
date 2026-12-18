// Making a new aggregate PAS index (interf.obj).
#include "fleet/tuple_s045.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct AggList *tls_ecd8;
extern __declspec(thread) unsigned tls_ece4;
extern __declspec(thread) tagBV **tls_ebf4;
extern __declspec(thread) unsigned tls_ec48;

struct AggList {
    AggList *next;
    int field_4;
    int field_8;
    int field_c;
};

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned __fastcall ItfNewPAS(int kind);

// @ 0x100b8b10 open regalloc: the original keeps the thread block in ebx, the chain in esi and the new record in edi; this build spills the arguments to the frame and uses a different chain cursor
unsigned __fastcall ItfGenAggregatePasIndex(tagBV *bv, int kind, int *out)
{
    AggList *p = tls_ecd8;
    for (; p; p = p->next) {
        if (p->field_4 == kind)
            break;
    }
    if (!p) {
        if (++tls_ece4 == 0x100) {
            *out = 1;
            return -1;
        }
        p = (AggList *)getmem(8, 0x14);
        p->field_4 = kind;
        p->next = tls_ecd8;
        tls_ecd8 = p;
    }
    unsigned pas = ItfNewPAS(kind);
    if (pas >= tls_ec48)
        tls_ebf4[pas] = bv;
    *out = 0;
    return pas;
}

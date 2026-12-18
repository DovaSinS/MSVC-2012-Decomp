// Trimming the set of registers the allocator may still use at a point.
#include "tuple.h"

struct tagBV { void *nodes; signed char width; };
extern __declspec(thread) unsigned char tls_state[0x11400];
void __fastcall SbvClrBit(void *, unsigned long);
struct tagREGION;
tagREGION *__fastcall RgnFindContainingFunclet(tagREGION *);

struct Funclet { char pad[4]; unsigned kind; };

// @ 0x10069320 open layout: most of the body lives in a cold piece after the early-out; the plain build keeps the funclet-kind tests and bit clears inline
void __fastcall NColMdTrimUseableRegisters(tagBV *bv, Tuple *t, Tuple *t2)
{
    unsigned char *st = *(unsigned char **)(tls_state + 0xdccc);
    int next = *(int *)(st + 0x84);
    if (next == *(int *)(st + 0x80))
        return;
    if (*(unsigned long *)(st + 0xe4) & 0x80000)
        return;
    Funclet *rgn = (Funclet *)RgnFindContainingFunclet((tagREGION *)t->block);
    unsigned kind = rgn->kind;
    if (kind >= 5 && kind <= 8) {
        void *temp = *(void **)(tls_state + 0x113f4);
        SbvClrBit(temp, *(unsigned long *)((char *)temp + 0x598));
        SbvClrBit(temp, *(unsigned long *)((char *)temp + 0xbd8));
        SbvClrBit(temp, *(unsigned long *)((char *)temp + 0x1218));
        SbvClrBit(temp, *(unsigned long *)((char *)temp + 0x1858));
    }
}

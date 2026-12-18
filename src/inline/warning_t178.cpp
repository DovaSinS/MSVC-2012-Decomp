// Creating an inlining warning and linking it into the thread-local warning list.
#include "fleet/tuple_s012.h"

struct tagSYMBOL;

struct tagINL_WARNING {
    tagINL_WARNING *next;          // +0
    unsigned int arg1;             // +4
    int arg2;                      // +8
    tagSYMBOL *sym;                // +0xc
    int field_10;
    int field_14;
    void *field_18;
    int field_1c;
};

struct TlsState {
    char pad_0[0x850];
    void *field_850;
    int field_854;
    char pad_858[0xdcb0 - 0x858];
    int field_dcb0;
    char pad_dcb4[4];
    int field_dcb8;
    char pad_dcbc[0xebac - 0xdcbc];
    tagINL_WARNING *field_ebac;
};
extern __declspec(thread) TlsState tls_0;

extern tagINL_WARNING *__fastcall InlAllocWarning();

// @ 0x101963d0 exact
void __fastcall InlCreateWarning(unsigned int a, int b, tagSYMBOL *sym)
{
    tagINL_WARNING *w = InlAllocWarning();
    w->arg1 = a;
    w->arg2 = b;
    w->sym = sym;
    w->field_10 = tls_0.field_dcb8;
    w->field_14 = tls_0.field_dcb0;
    w->field_18 = tls_0.field_850;
    w->field_1c = tls_0.field_854;
    w->next = 0;
    *(tagINL_WARNING **)tls_0.field_ebac = w;
    tls_0.field_ebac = w;
}

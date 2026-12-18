// Freeing OP_FINALLYRET entries from the current SEH scope (except.obj).
#include "fleet/tuple_s078.h"
struct SehFlags { char pad[0xe8]; unsigned char flags; };
struct Inner { Inner *next; int field_4; };
struct Outer { Outer *next; int kind; char pad[0x4c]; Inner *field_54; int field_58; };
char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) SehFlags *tls_dccc;
extern __declspec(thread) Outer *tls_dbf4;

// @ 0x10225b80 exact
void __fastcall SehFreeOPFINALLYRET(Tuple *t)
{
    if (tls_dccc->flags & 2)
        return;
    Outer *p = tls_dbf4;
    for (;;) {
        if (p->kind == 2 && p->field_58 == (int)t) {
            p->field_58 = 0;
            return;
        }
        p = p->next;
    }
}

// @ 0x10225b30 exact
void __fastcall SehFreeOPFINALLYCALL(Tuple *t)
{
    if (tls_dccc->flags & 2)
        return;
    Outer *o = tls_dbf4;
    for (;;) {
        if (o->kind == 2) {
            Inner *p = o->field_54;
            while (p) {
                if (p->field_4 == (int)t) {
                    p->field_4 = 0;
                    return;
                }
                p = p->next;
            }
        }
        o = o->next;
    }
}

// @ 0x10225ad0 exact
void __fastcall SehCopyOPFINALLYCALL(Tuple *a, Tuple *b)
{
    if (tls_dccc->flags & 2)
        return;
    Outer *o = tls_dbf4;
    for (;;) {
        if (o->kind == 2) {
            Inner *p = o->field_54;
            while (p) {
                if (p->field_4 == (int)a) {
                    Inner *n = (Inner *)getmem(0, 8);
                    n->field_4 = (int)b;
                    n->next = p->next;
                    p->next = n;
                    return;
                }
                p = p->next;
            }
        }
        o = o->next;
    }
}

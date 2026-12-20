// interf.obj: worst-case PAS for a tracked definition.
#include "internal.h"

struct tagPAS;
struct PASENTRY {               // 0x18 bytes
    int field_0;
    tagPAS *field_4;            // the PAS set recorded for this index
    int field_8[4];
};
struct DEFLINK {                // an operand of the tuple's destination list
    unsigned char field_0[4];
    DEFLINK *next;
    unsigned char field_8[0x10];
    unsigned index;             // index into the PAS table; 0 when not tracked
};
extern __declspec(thread) PASENTRY *tls_ec28;       // the table of PAS entries
extern __declspec(thread) tagSYM *tls_ec30;         // the worst-case PAS symbol

tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

struct TupleWithDst {
    unsigned char field_0[0x34];
    DEFLINK *dst;
};

// @ 0x10190800 forced frame align pad
void __fastcall SetWorstPasForTrackingDef(Tuple *t, tagSYM *sym)
{
    DEFLINK *d = (DEFLINK *)t->dst;
    if (d) {
        do {
            if (d->index) {
                PASENTRY *e = &tls_ec28[d->index];
                e->field_4 = AddToPas(e->field_4, tls_ec30, 8);
                e->field_4 = AddToPas(e->field_4, sym, 8);
            }
            d = d->next;
        } while (d);
    }
}

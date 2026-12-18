// Simulating the effect of an assignment on the tracked operand sets.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) char *tls_ec28;
extern __declspec(thread) tagSYM *tls_ec30;

int __fastcall ProcessOprBeingTracked(Tuple *opr, tagBV *bv, void *def);
void __fastcall ProcessOprGoingGlobal(Tuple *opr, tagBV *bv);
struct tagPAS;
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool);

struct OpInfo { char pad_0[0xa]; unsigned char byte_a; char pad_b[0xd]; void *field_18; };

// @ 0x10190740 open regalloc: the original keeps the operand in esi, the def-info pointer in edi and the TLS base in a stack slot, and pushes the def-info as a stack argument to ProcessOprBeingTracked; this build computes the def-info into a plain local and uses different registers. The `byte_a & 0x10` branch and the `(1u << kind) & 6` branch are also placed in the opposite order by the profile.
void __fastcall ItfSimulateAssignEffect(Tuple *t, Tuple *opr, SCOPESTACK *stack, unsigned index, tagBV *bv)
{
    void *def = (char *)tls_ec28 + (unsigned)t->prev * 0x18;
    int tracked = ProcessOprBeingTracked(opr, bv, def) != 0;
    OpInfo *info = (OpInfo *)t->sym;
    if (info->byte_a & 0x10) {
        ProcessOprGoingGlobal(opr, bv);
        if (tracked) {
            tagPAS *pas = AddToPas((tagPAS *)t->dst, tls_ec30, 8);
            void **slots = (void **)stack;
            pas = AddToPas(pas, (tagSYM *)slots[index], 8);
            t->dst = (Tuple *)pas;
        }
    } else if ((1u << t->kind) & 6) {
        if (!info->field_18)
            ProcessOprGoingGlobal(opr, bv);
    }
}

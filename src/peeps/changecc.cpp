// Changing the condition code of a branch, SSA peepholes.
#include "tuple.h"

extern unsigned char __fastcall CCPTupCondcode(Tuple *t);
extern void __fastcall LoCorrectCBranch(Tuple *t, unsigned char cc);
extern int __fastcall MapOpcode(int op);
extern void __fastcall PogoFixCBranch(Tuple *t, unsigned char cc);
extern int TupCCEncode[256];
extern int MdCCToCMovccInstr[256];
extern int MdCCToSetccInstr[256];
extern int tls_index;
extern __declspec(thread) int tls_1073c;

// @ 0x10081650 open other: the original splits the opcode rewrite by a 0x4f5 bound and has a separate 0x10/0x11/tls path, with profile-driven block order; this source covers all the paths but the compiler chooses a different layout
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc)
{
    if (cc == CCPTupCondcode(t))
        return;
    if ((unsigned)t->opcode > 0 && (unsigned)t->opcode < 0x4f5) {
        LoCorrectCBranch(t, cc);
        if (t->kind == 0x11) {
            if (tls_1073c != 0) {
                PogoFixCBranch(t, cc);
            } else {
                unsigned char c = t->condition;
                c ^= cc;
                c &= 0x1f;
                t->condition ^= c;
            }
        } else if (t->kind == 0x10) {
            t->field_3c = cc;
        }
    } else if (t->opcode <= 0x31) {
        t->opcode = MapOpcode(MdCCToCMovccInstr[TupCCEncode[cc]]);
    } else {
        t->opcode = MdCCToSetccInstr[TupCCEncode[cc]];
    }
}

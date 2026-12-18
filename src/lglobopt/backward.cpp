// Walking a function's tuples backwards, extending the dead ranges of selected opcodes.
#include "tuple.h"

struct FuncBlock {
    char pad_0[4];
    struct FuncList *list;                     // +4
};
struct FuncList {
    char pad_0[0x20];
    Tuple *first;                              // +0x20
};
struct tagFUNC {
    char pad_0[8];
    FuncBlock *block;                          // +8
    char pad_c[0x48 - 0xc];
    unsigned lineBase;                         // +0x48
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_dcbc;
extern __declspec(thread) unsigned tls_dcb0;

void __fastcall LgoGenerateDUChains(tagFUNC *func);
void __fastcall LgoFreeDUChains(tagFUNC *func);
void __fastcall LmdTryDeadExtendOpt(Tuple *t, unsigned size);

// @ 0x1007b820 open layout: the profile moves the three LmdTryDeadExtendOpt call sites into the cold area and inverts the final dispatch je/jne; the switch itself matches byte for byte
void __fastcall LgoOptimizeBackward(tagFUNC *func, int)
{
    LgoGenerateDUChains(func);
    Tuple *t = func->block->list->first;
    if (t) {
        (void)tls_index;
        while (t) {
            if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x529 && t->opcode != 0x52a) {
                tls_dcbc = t->line;
                if (t->line) {
                    tls_dcb0 = t->line + func->lineBase;
                    switch (t->opcode) {
                    case 0x15b: case 0x160:
                        LmdTryDeadExtendOpt(t, 8);
                        break;
                    case 0x15c: case 0x161:
                        LmdTryDeadExtendOpt(t, 0x10);
                        break;
                    case 0x15d: case 0x162:
                        LmdTryDeadExtendOpt(t, 0x20);
                        break;
                    }
                }
            }
            t = t->prev;
        }
    }
    LgoFreeDUChains(func);
}

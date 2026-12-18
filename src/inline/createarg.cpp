// Building the argument list of an inline call out of the actual arguments.
#include "inlcommon.h"

struct tagSYM2 {
    char pad_0[8];
    int opcode;
    char pad_c[0xc];
    int field_18;
    char pad_1c[0x14];
    Tuple *src;
    char pad_34[4];
    Tuple *next;
};

extern int g_103e7a80;
extern int g_103e7a84;

// @ 0x100baf10 open layout: the original walks the actual arguments and the source list together, with the rare
// linked-list copy path in a cold block; the build's loop DAG and register allocation differ
Tuple *__fastcall CreateOpInlineArg(Tuple *t, tagTUPLELIST **marks)
{
    Tuple *result = 0;
    Tuple *arg = t->src->next;
    Tuple *head = arg;
    int count = 1;
    unsigned char flag = 0;
    if (!arg)
        return 0;

    while (arg) {
        char *sym = (char *)arg->sym;
        char *decl = *(char **)(sym + 0x18);
        if (*(int *)(decl + 8) == 0x57a) {
            Tuple *sub = *(Tuple **)(decl + 0x30);
            if (sub) {
                unsigned char k = sub->kind;
                if (((1u << k) & 6) != 0) {
                    char *inner = *(char **)(*(char **)(sub->sym) + 0xc);
                    if (!*(int **)(inner + 0xc) || !*(int **)(inner + 4))
                        break;
                    if (*(unsigned char *)(inner + 8) == 4) {
                        Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103e7a80, count - 1);
                        result = Tuple::AppendSrc(result, c, result);
                        arg = arg->next;
                        ++count;
                        continue;
                    }
                }
            }
        } else {
            Tuple *sub = *(Tuple **)(decl + 0x30);
            if (sub) {
                unsigned char k = sub->kind;
                if (((1u << k) & 6) != 0) {
                    char *inner = *(char **)(*(char **)(sub->sym) + 0xc);
                    if (!*(int **)(inner + 0xc) || !*(int **)(inner + 4))
                        break;
                    if (*(unsigned char *)(inner + 8) == 4) {
                        Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103e7a80, count - 1);
                        result = Tuple::AppendSrc(result, c, result);
                        arg = arg->next;
                        ++count;
                        continue;
                    }
                }
                sub = sub->next;
                if (sub) {
                    unsigned char k2 = sub->kind;
                    if (((1u << k2) & 6) != 0) {
                        char *inner = *(char **)(*(char **)(sub->sym) + 0xc);
                        if (!*(int **)(inner + 0xc) || !*(int **)(inner + 4))
                            break;
                        if (*(unsigned char *)(inner + 8) == 4)
                            flag = 1;
                    }
                }
            }
        }
        if (flag) {
            Tuple::UnlinkSrc(t, arg, 0);
            Tuple::RemoveDst(arg, (Tuple *)*(char **)(decl + 0x34));
            break;
        }
        if (!result) {
            TupleType ty = *(TupleType *)&g_103e7a84;
            result = Tuple::MakeInstr(0x52b, ty, 0, 0);
            result->field_3c = -1;
            WrnUpdateMarklist(marks, result, arg);
            result = Tuple::AppendSrc(result, arg->src, result);
            arg = head;
        }
        arg = arg->next;
        ++count;
    }
    return result;
}

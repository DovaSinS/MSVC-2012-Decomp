#include "impl.h"

enum SR_Action { SR_None = 0, SR_Add = 1, SR_Rotate = 2 };

// Try to strength-reduce one variable of a loop: look the variable up in the
// induction-variable hash, verify that its definition is an induction
// instruction in the loop, clone the instruction chain and record the new
// induction variable.
// @ 0x1004a8c0 open other: the list/array walks, the hash-table calls and the
// compiler's register allocation are reconstructed but not byte exact.
Tuple *__fastcall LurTryStrengthReduceVar(tagLOOP *loop, Tuple *t, TupleType type, SR_Action action)
{
    LurTls *st = &tls_0;
    tagBLOCK *block = *(tagBLOCK **)((char *)loop + 0x14);
    Tuple *result = 0;

    if (!block)
        return 0;

    Tuple *found = LurFindInIvHash(*(Tuple **)((char *)t + 0x34), block, (int)type.bits, (int)action);
    if (found)
        return found;

    // Walk the definition chain of the variable, collecting new instructions.
    Tuple *arr[8];
    int n = 1;
    arr[0] = t;
    Tuple *cur = *(Tuple **)((char *)t + 0x18);
    while (n < 8 && cur) {
        Tuple *def = *(Tuple **)((char *)arr[0] + 0x18);
        if (!LurIsInstrInLoop(loop, def))
            break;
        if (!LurIsIvInstr(def, (int)action)) {
            cur = *(Tuple **)((char *)def + 4);
            continue;
        }
        Tuple *src = def->src;
        Tuple *iv = 0;
        int a = 0;
        if (!src || !LurIsIvSrc(loop, src, def, &iv, &a, (int)action))
            break;

        Tuple *newInstr = LurStrengthReductionNewInstr(def, type, (int)action);
        if (!newInstr)
            break;
        unsigned char kind = *(unsigned char *)((char *)def + 0xc);
        unsigned long mask = 1u << kind;
        if ((mask & 6) && !*(void **)((char *)*(Tuple **)((char *)def + 0x24) + 0x18)) {
            Tuple::InsertAfter(newInstr, def);
            if (newInstr->opcode != 0x529)
                arr[n++] = newInstr;
        }
        newInstr->field_2c = def->field_2c;

        Tuple *s = *(Tuple **)((char *)def + 0x30);
        while (s) {
            LurStrengthReduceAppendSrc(newInstr, s, type, &arr[n], &a, block, (int)action);
            s = s->next;
        }
        *(unsigned *)((char *)found + 0x1c) &= ~0x40;
        Tuple::AppendDst((Tuple *)found, newInstr);
        ++result;
        cur = 0;
    }

    // Re-insert the collected instructions into the tree in order.
    for (int j = 0; j < n; ++j)
        LurInsertTree(arr[j]);

    LurAddToIvHash(*(Tuple **)((char *)t + 0x34), result, type, (int)action, 0);
    LurStrengthReduceInitialValue(loop, t, result, type, (int)action);
    (void)st;
    return result;
}

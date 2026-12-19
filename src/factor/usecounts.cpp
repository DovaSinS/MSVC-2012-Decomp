// Recursively counts operand uses for factoring, skipping wrapper opcodes.
class Tuple {
public:
    int pad_00;
    Tuple *next;    // 0x04
    unsigned long opcode; // 0x08
    char pad_0c[0x24];
    Tuple *srcs;    // 0x30
};

void __fastcall FactHashAdd(Tuple *t);

// @ 0x10189a50 open 96% frame: whole body; with layout:0,1,2,4,6,7,8,9,5,3 every instruction matches except push edi shrink-wrapped inside the loop instead of in the prologue
void __fastcall FactUseCounts(Tuple *t, unsigned long recurseOp, unsigned long unwrapOp)
{
    for (Tuple *s = t->srcs; s; s = s->next) {
        Tuple *cur = s;
        if (cur->opcode == unwrapOp)
            cur = cur->srcs;
        if (cur->opcode == recurseOp)
            FactUseCounts(cur, 0x4f6, unwrapOp);
        else
            FactHashAdd(cur);
// factor.obj: counting the uses of a tuple's factors.

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    char field_c[0x30 - 0x0c];
    Tuple *src;                     // 0x30
};

void FactHashAdd(Tuple *t);

// Adds each factor of t to the hash; a factor whose opcode is c counts the factors of its own source instead, and
// one of opcode b recurses with 0x4f6 in place of b.
// @ 0x10189a50 open 100% frame: the original saves edi in the prologue and pops it on the null path; this build pushes it after the null test, with every option of tools/check.py --try
void FactUseCounts(Tuple *t, const unsigned long b, const unsigned long c)
{
    for (Tuple *e = t->src; e; e = e->next) {
        Tuple *f;
        if (e->opcode == c)
            f = e->src;
        else
            f = e;
        if (f->opcode != b) {
            FactHashAdd(f);
        } else {
            FactUseCounts(f, 0x4f6, c);
        }
    }
}

// Address-mode rewrites: an add becomes an LEA, an LEA becomes an add again.

struct tagGOPTLIST;

struct tagSYM {
    char field_0[0x60];
    tagGOPTLIST *field_60;          // the list the walk visits
};

// The part of a tuple these functions read.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned int type;              // the low 12 bits: the operand's type
    int field_14;
    Tuple *prev;
    unsigned int field_1c;          // the low byte holds flags of a leaf
    int field_20;
    int field_24;                   // a leaf's symbol
    int field_28;
    int field_2c;
    Tuple *src;

    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
};

Tuple *__fastcall GoptWalkList(tagGOPTLIST **cursor);
Tuple *__fastcall LoptGenAddressModeExpression(Tuple *t, Tuple *src);
Tuple *__fastcall LoptFoldToEa(Tuple *other, Tuple *sym);
unsigned long __fastcall MapOpcode(unsigned long op);

// Turn every LEA of the list back into an add of the same operands.
// @ 0x1019fb70 forced 0,3,1,2,4
void __fastcall LoptUndoOplea(tagSYM *sym)
{
    tagGOPTLIST *cursor = sym->field_60;
    for (;;) {
        Tuple *t = GoptWalkList(&cursor);
        if (!t)
            break;
        if (t->opcode == 0x51e) {
            Tuple *ea = LoptGenAddressModeExpression(t, t->src);
            Tuple::ReplaceSrc(t, t->src, ea);
            t->opcode = MapOpcode(0x510);
        }
    }
}

// @ 0x100e82f0 open schedule: same instructions; the original pushes esi/edi before the early-return test (no shrink-wrapping), uses and eax,6 where we use test al,6, and puts the loop-next block at the end
void __fastcall LoptRewriteAddAsLEA(Tuple *t, tagSYM *sym)
{
    if (t->opcode == 0x52c && ((unsigned short)t->type & 0xfff) == 8) {
        Tuple *other = t->src;
        for (Tuple *s = other; s; s = s->next) {
            if (((1 << s->kind) & 6) && (tagSYM *)s->field_24 == sym && !(s->field_1c & 0x80)) {
                if (other == s)
                    other = other->next;
                Tuple *ea = LoptFoldToEa(other, s);
                if (ea) {
                    t->opcode = MapOpcode(0x51e);
                    Tuple::RemoveSrc(t, s);
                    Tuple::ReplaceSrc(t, other, ea);
                }
                return;
            }
        }
    }
}

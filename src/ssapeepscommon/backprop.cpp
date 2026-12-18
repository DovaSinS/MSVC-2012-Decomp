class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    volatile int field_28;          // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

typedef Tuple *(__fastcall *StepFn)(Tuple *, Tuple *, Tuple *);
int __fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *, Tuple *);
int __fastcall PpCanPropagateBackwardStep(Tuple *, StepFn);

// @ 0x10185b60 open other: the walk over the backward propagation chain and the two rare blocks at 0x102cb6ad and 0x102cb718 are not reproduced exactly.
int __fastcall PpCanPropagateBackward(Tuple *a, Tuple *b, Tuple *c, Tuple *d, StepFn step)
{
    if (c->field_2c == b->field_2c)
        return !ItfUseOrDefInRange((Tuple *)step, b->prev, a, c);

    if (ItfUseOrDefInRange((Tuple *)step, c->next, a, c))
        return 0;
    if (ItfUseOrDefInRange((Tuple *)step, b->prev, c, a))
        return 0;

    Tuple *blk = c->next;
    if (blk && blk->next) {
        Tuple *owner = blk->next;
        owner->field_14 &= ~0x100000u;
        for (Tuple *p = blk; p; p = p->next) {
            if (p->field_14 & 0x100000u)
                break;
        }
    }
    if (!PpCanPropagateBackwardStep(a, step))
        return 0;
    return 1;
}

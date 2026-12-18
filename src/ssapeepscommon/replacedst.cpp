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
    unsigned field_1c;              // 0x1c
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

void __fastcall UnlinkDst(Tuple *, Tuple *);
void __fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
void __fastcall SymSetSyDef(void *, Tuple *);

// @ 0x10186410 open frame: the original reserves two stack words and moves the SymSetSyDef path to 0x102cd4b9; the build drops the frame and uses different flags tests.
void __fastcall PpSsaTupReplaceDst(Tuple *t, Tuple *dst)
{
    if (!(dst->field_1c & 0x40))
        return;
    UnlinkDst(t, dst->prev);
    ReplaceDst(t, t->dst, dst);
    dst->prev = t;
    if (((1u << dst->kind) & 6) == 0)
        return;
    Tuple *sym = (Tuple *)dst->field_24;
    if (!sym || sym->field_1c)
        return;
    void *leaf = *(void **)&sym->vtable;  // field_0c of the symbol
    if (!leaf)
        dst->field_1c = (unsigned)t;
    else
        SymSetSyDef(leaf, t);
}

// Transferring label references between tuples.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    struct { unsigned bits; } type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;

    static void RemoveLabel(Tuple *);
};

// tagBLOCK's flag word at +0x47.
#pragma pack(push, 1)
struct BlockBits {
    char pad[0x47];
    unsigned short flags;
};
#pragma pack(pop)

void FgTransferLabelRefsNoRemove(Tuple *, Tuple *);
int FgCantCoalesceLabel(Tuple *);
void FgCoalesceNBRefs(Tuple *, Tuple *);

// @ 0x101a3310 open layout: the instructions match but the build inverts both branches and the original reserves a dead stack word with no tail-jump
int __fastcall FgTransferLabelRefs(Tuple *a, Tuple *b)
{
    FgTransferLabelRefsNoRemove(a, b);
    if (FgCantCoalesceLabel(a))
        return 0;
    if (((BlockBits *)a->field_2c)->flags & 1) {
        FgCoalesceNBRefs(a, b);
        return 0;
    }
    Tuple::RemoveLabel(a);
    return 1;
}

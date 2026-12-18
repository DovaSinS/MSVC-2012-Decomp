// Copying a tuple's debug tags and region (vectoriser).
struct tagREGION;
class TupleType { public: unsigned bits; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagREGION *block;                       // +0x1c
    static void __fastcall CopyDebugTags(Tuple *, Tuple *);
    void set_region(tagREGION *);
};

// @ 0x1004d700 exact
void __fastcall VNF_CopyDebugTagsAndRegion(Tuple *dst, Tuple *src)
{
    Tuple::CopyDebugTags(dst, src);
    dst->set_region(src->block);
}

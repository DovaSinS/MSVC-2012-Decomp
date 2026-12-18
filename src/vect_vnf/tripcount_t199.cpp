// Building a vectoriser trip count from a loop's bounds.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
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
    void *field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
};

struct TripInfo {
    Tuple *field_0;
    Tuple *field_4;
    char pad[0x14];
    Tuple *field_1c;
    char pad2[0x19];
    unsigned char kind;                    // +0x39
};

Tuple *__fastcall VNF_GenerateTripCount(Tuple *, Tuple *, Tuple *, __int64, TupleType, bool, bool, bool);

// @ 0x101a6e90 open frame: the original aligns esp to 8 (and esp,0xfffffff8 / sub esp,0xc) to hold the two halves of the trip count and y; the build uses a plain 0x10-byte frame. An aligned local, a union, volatile and /O2 /Ob1 /ltcg did not produce the aligned prologue
Tuple *__fastcall VNF_GenerateTripCount(Tuple *t, TupleType type, bool a, Tuple *b)
{
    TripInfo *info = (TripInfo *)t->field_3c;
    Tuple *x = Tuple::Copy(info->field_4, MEMPOOL_DEFAULT);
    Tuple *y = Tuple::Copy(info->field_0, MEMPOOL_DEFAULT);
    Tuple *z = info->field_1c;
    __int64 count = (__int64)(unsigned long)z->field_28 | ((__int64)(unsigned long)z->field_2c << 32);
    bool cond = (info->kind == 5 || info->kind == 6);
    return VNF_GenerateTripCount(t, y, x, count, type, a, cond, b);
}

// Indirect-store test in lowerw.obj.
class Tuple;
struct tagSYM;
extern unsigned char __fastcall WvmSymRequiresIndir(tagSYM *sym);

class Tuple {
public:
    char pad_0[8];
    int opcode;          // +8
    char pad_c[4];
    int field_10;        // +0x10
    char pad_14[0x20];
    tagSYM *field_34;    // +0x34
};
struct tagSYM {
    char pad_0[0xc];
    unsigned char kind;  // +0xc
    char pad_d[0x17];
    void *field_24;      // +0x24
};

// @ 0x100ebbb0 forced 0,1,2,4,6,7,8,5,3
int __fastcall WvmLoIsIndirectStore(Tuple *t)
{
    tagSYM *p = t->field_34;
    if (!p)
        return 0;
    if (t->opcode == 0x525 && (t->field_10 & 0x1f000) != 0x7000)
        return 0;
    unsigned char k = p->kind;
    if (k == 6)
        return 1;
    if (k != 2)
        return 0;
    return (unsigned char)WvmSymRequiresIndir((tagSYM *)p->field_24);
}

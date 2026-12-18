// A cheap, block-order-based dominator test between two instructions.
struct tagBV;
struct Nest {
    char pad_0[0x9c];
    tagBV *bv_9c;                                // +0x9c
    char pad_a0[0xc];
    Nest *owner;                                 // +0xac
    char pad_b0[8];
    unsigned bit;                                // +0xb8
};

class Tuple {
public:
    char pad_0[4];
    Tuple *next;                                 // +4
    int opcode;                                  // +8
    unsigned char kind;                          // +0xc
    char pad_d[0x1f];
    Nest *nests;                                 // +0x2c
};

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1018eae0 forced 0,1,2,3,4,8,5,6,7,9
unsigned char __fastcall GoptQuickInstrDominates(Tuple *a, Tuple *b)
{
    Nest *na = a->nests;
    Nest *nb = b->nests;
    if (na == nb) {
        for (Tuple *p = a; p; p = p->next) {
            if (p->kind == 0x19)
                return false;
            if (p == b)
                return true;
        }
        return false;
    }
    return FbvTestBit(nb->bv_9c, na->bit) != 0 && na->owner == nb->owner;
}

// Whether a tuple may be hoisted out of a loop by invariant-code motion.
struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

struct tagSYM {
    char field_0[0x20];
    unsigned long bitIndex;                 // 0x20
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    char pad[0x18];
    tagSYM *sym;                            // 0x24
};

extern __declspec(thread) tagBV *tls_de28;  // symbols altered inside the loop
extern __declspec(thread) tagBV *tls_de1c;
extern __declspec(thread) tagBV *tls_de14;

// @ 0x1015b830 forced 0,2,4,5,3,1
int __fastcall GoptInvariantCodeMotionOk(Tuple *t)
{
    unsigned long bit = t->sym->bitIndex;
    if (!SbvTestBit(tls_de28, bit))
        return 0;
    if (SbvTestBit(tls_de1c, bit) || !SbvTestBit(tls_de14, bit))
        return 1;
    return 0;
}

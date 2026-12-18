// End-of-pass cleanup of the per-thread SSA bookkeeping.
struct tagBV;
struct tagFUNC;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[0x2b];                 // 0x0d..0x37
    static void __fastcall FreeList(Tuple *);
};

struct ThreadState {
    char pad[0x11ccc];
    tagBV *pbv;                     // 0x11ccc
    void *field_11cd0;              // 0x11cd0
    char pad2[0x123e0 - 0x11cd4];
    unsigned nextId;                // 0x123e0
    Tuple **tuples;                 // 0x123e4
    unsigned *ids;                  // 0x123e8
    unsigned *previous;             // 0x123ec
};

extern __declspec(thread) ThreadState tls_0;

void __fastcall BvFreePbv(tagBV *);

// @ 0x1007cd30 exact
void __fastcall CleanSsaEnd(tagFUNC *)
{
    for (unsigned i = 0; i < tls_0.nextId; ++i) {
        Tuple *t = tls_0.tuples[i];
        if (t)
            Tuple::FreeList(t);
    }
    BvFreePbv(tls_0.pbv);
    tls_0.pbv = 0;
    tls_0.nextId = 0;
    tls_0.tuples = 0;
    tls_0.field_11cd0 = 0;
    tls_0.ids = 0;
}

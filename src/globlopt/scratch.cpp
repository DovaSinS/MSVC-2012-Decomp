// The loop optimiser's scratch list: clear it, and free it for good.
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

extern __declspec(thread) Tuple *tls_ddec;   // scratch list
extern __declspec(thread) Tuple *tls_ddf0;   // scratch tail
extern __declspec(thread) Tuple *tls_dde4;   // the calculation list

void LoptScratchClear();

void LoptCalcClear();

// @ 0x1015bb70 exact
void LoptScratchTerm()
{
    LoptScratchClear();
    Tuple::Free(tls_ddec);
    Tuple::Free(tls_ddf0);
    tls_ddec = 0;
    tls_ddf0 = 0;
}

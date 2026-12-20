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

// LoptScratchClear (0x1015bbb0) is in loptscratchclear_1015bbb0_ltcg.cpp.

// LoptCalcClear (0x10160ba0) is in loptscratchclear_1015bbb0_ltcg.cpp.

void LoptScratchTerm();

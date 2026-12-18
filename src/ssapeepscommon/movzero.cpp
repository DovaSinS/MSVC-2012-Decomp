// Turn a suitable tuple into a zero-producing move.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[3];                    // 0x0d..0x0f
    unsigned short type;            // 0x10
    char pad2[6];                   // 0x12..0x17
    unsigned field_18;              // 0x18
    unsigned field_1c;              // 0x1c
    unsigned field_20;              // 0x20
    char pad3[4];                   // 0x24..0x27
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *__fastcall PrependSrc(Tuple *, Tuple *);
};

struct ThreadState {
    char pad[0xdd00];
    int strictChecks;
};

extern __declspec(thread) ThreadState tls_8;

void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpAddCcDst(Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
unsigned __fastcall MapOpcode(unsigned);

// @ 0x10076230 open layout: the profile moved the rewrite block into the cold area; this build also merges the early returns into one epilogue, uses ecx rather than edx as the persistent zero, and reloads the source from t instead of keeping it in edi
int __fastcall PpSsaMovZero(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (src->kind != 7)
        return 0;
    if (1 == (t->type & 0xfff))
        return 0;
    if (tls_8.strictChecks != 0) {
        if (t->dst->kind != 1)
            return 0;
        void *reg = *(void **)((char *)t->dst + 0x28);
        if (!reg || *(unsigned char *)((char *)reg + 8) != 1)
            return 0;
        if (src->field_28 != 0 || src->field_2c != 0)
            return 0;
        if (PpCcLiveAtTuple(t))
            return 0;
    }
    if ((t->dst->field_1c & 0x100) != 0)
        return 0;
    SsaRemoveAllUses(t);
    Tuple::PrependSrc(t, t->dst);
    src->field_18 = 0;
    PpAddCcDst(t);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(0xa);
    *out = t;
    return 1;
}

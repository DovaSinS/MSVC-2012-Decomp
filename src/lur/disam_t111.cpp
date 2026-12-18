// Disassembler's expression parser in the loop unroller (lur.obj).
#include <stddef.h>

struct Tuple;
struct tagSYM { char pad_0[0x18]; Tuple *field_18; };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    char pad_d[0x17];
    tagSYM *field_24;           // 0x24
    char pad_28[8];
    Tuple *src;                 // 0x30
};

int __fastcall DisamParseExpr(Tuple *t);
int __fastcall DisamParseMultiply(Tuple *t);
int __fastcall DisamParseTerminal(Tuple *t);

__declspec(thread) char tls_pad_f5a8[0xf5a8];
__declspec(thread) int tls_f5a8;

static __forceinline int ParseSrc(Tuple *s)
{
    if (((1 << s->kind) & 6) != 0 && s->field_24->field_18)
        return DisamParseExpr(s->field_24->field_18);
    return DisamParseTerminal(s);
}

// @ 0x101b18f0 open regalloc: the profiled build keeps t in EDI and the 1 constant in ESI and repeats the two-operand helper; our compiler picks ESI for t, EBX for 1, and a different switch epilogue
int __fastcall DisamParseExpr(Tuple *t)
{
    switch (t->opcode) {
    case 0x516:
        tls_f5a8 = ~tls_f5a8;
        if (!ParseSrc(t->src))
            return 0;
        tls_f5a8 = ~tls_f5a8;
        return 1;
    case 0x52c:
        if (!ParseSrc(t->src))
            return 0;
        if (!ParseSrc(t->src->next))
            return 0;
        return 1;
    case 0x52d:
        if (!ParseSrc(t->src))
            return 0;
        tls_f5a8 = ~tls_f5a8;
        if (!ParseSrc(t->src->next)) {
            tls_f5a8 = ~tls_f5a8;
            return 0;
        }
        return 1;
    case 0x52e:
    default:
        if (DisamParseMultiply(t))
            return 1;
        return 0;
    }
}

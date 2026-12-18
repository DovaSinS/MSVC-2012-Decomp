// Inserting one prefetch into a loop (lur.obj).
#include "lur.h"
#include "tuple.h"

struct tagLOOP;

int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurFindTuple(Tuple *t, Tuple **list, int count);
Tuple *__fastcall LurInsertIndirPrefetch(tagLOOP *loop, Tuple *t, int a, int b);
extern "C" __int64 __cdecl alldiv(long, long, long, long);
extern const unsigned long RegAttrib[];

namespace {

struct PhaseState {
    char pad_0[0x35c];
    unsigned short mode;                           // 0x35c
};

struct RegSym {
    unsigned char kind;                            // 0
    char pad_1[0x1f];
    unsigned number;                               // 0x20
};

struct RefNode {
    int flags;                                     // 0
    char pad_4[0x10];
    RefNode *next;                                 // 0x14
    RefNode *inner;                                // 0x18
    char pad_1c[0x18];
    int field_34;                                  // 0x34
};

struct Candidate {
    int opcode;                                    // 8
    unsigned char kind;                            // 0xc
    char pad_d[0xb];
    RefNode *ref;                                  // 0x18
    char pad_1c[0xc];
    RegSym *reg;                                   // 0x28
    tagSYM *sym;                                   // 0x2c
    Candidate *field_30;                           // 0x30
};

struct CountHolder {
    char pad_0[0xd0];
    __int64 count;                                 // 0xd0
};

struct LimitSym {
    char pad_0[0xd0];
    __int64 limit;                                 // 0xd0
};

} // namespace

extern __declspec(thread) char tls_pad_850[0x850];
extern __declspec(thread) PhaseState *tls_850;
extern __declspec(thread) char tls_pad_1073c[0xfee8];
extern __declspec(thread) int tls_1073c;

// @ 0x1008a0f0 open layout: the profiled build moves all but the TLS guard into a cold piece, keeps the worklist in a fixed 16-entry frame array and rotates several loops; this compiler lays the body out inline, so the block placement and the register assignment of the hot/cold paths cannot be reproduced without the profile
void __fastcall LurInsertOnePrefetch(Tuple *t, tagLOOP *loop, int start)
{
    if (tls_850->mode != 1)
        return;
    if (!start)
        return;

    Candidate *collected[16];
    int count = 0;
    for (unsigned index = 0; index < 16; ++index)
        collected[index] = 0;

    Candidate *cur = *(Candidate **)((char *)t + 0x30);
    while (cur) {
        unsigned char k = cur->kind;
        unsigned bits = 1u << k;
        bool checkReg = (bits & 6) != 0;
        if (!checkReg && (bits & 0x60) == 0) {
            cur = *(Candidate **)((char *)cur + 4);
            continue;
        }
        if (checkReg) {
            RegSym *reg = cur->reg;
            if (!reg || reg->kind != k || (RegAttrib[reg->number] & 4)) {
                cur = *(Candidate **)((char *)cur + 4);
                continue;
            }
        }
        RefNode *ref = cur->ref;
        if (!ref || (ref->flags & 3) == 1) {
            cur = *(Candidate **)((char *)cur + 4);
            continue;
        }
        Candidate *inner = (Candidate *)ref->inner;
        if (!inner || ((RefNode *)inner)->field_34 == 0 || LurIsInstrInLoop(loop, (Tuple *)inner)) {
            cur = *(Candidate **)((char *)cur + 4);
            continue;
        }
        if (LurFindTuple((Tuple *)inner, (Tuple **)collected, count + 1)) {
            cur = *(Candidate **)((char *)cur + 4);
            continue;
        }
        int op = inner->opcode - 0x510;
        bool keep = op == 0 || op == 2 || op == 0x19 || op == 0x1c;
        if (op == 0x1c) {
            Candidate *via = *(Candidate **)((char *)inner + 0x30);
            via = *(Candidate **)((char *)via + 4);
            keep = via && via->kind == 7;
        }
        if (!keep)
            return;
        if (count >= 16)
            return;
        collected[count++] = inner;
        cur = *(Candidate **)((char *)cur + 4);
    }

    for (unsigned scan = 1; scan < (unsigned)count; ++scan) {
        Candidate *next = collected[scan];
        cur = next;
        while (cur) {
            unsigned char k = cur->kind;
            unsigned bits = 1u << k;
            bool checkReg = (bits & 6) != 0;
            if (!checkReg && (bits & 0x60) == 0) {
                cur = *(Candidate **)((char *)cur + 4);
                continue;
            }
            if (checkReg) {
                RegSym *reg = cur->reg;
                if (!reg || reg->kind != k || (RegAttrib[reg->number] & 4)) {
                    cur = *(Candidate **)((char *)cur + 4);
                    continue;
                }
            }
            cur = *(Candidate **)((char *)cur + 4);
        }
    }

    for (unsigned i = 0; i < (unsigned)count; ++i) {
        Candidate *c = collected[i];
        if (c->opcode != 0x512)
            continue;
        if (((Candidate *)((char *)c + 0x18))->kind != 0x12)
            continue;
        if (*(unsigned short *)((char *)((Candidate *)((char *)c + 0x18)) + 0x48) == 0x20b)
            continue;
        if (tls_1073c != 2)
            continue;
        CountHolder *header = *(CountHolder **)((char *)loop + 0x14);
        __int64 quotient = alldiv(8, 0, (long)(header->count >> 32), (long)header->count);
        LimitSym *sym = (LimitSym *)c->sym;
        if (sym->limit < quotient)
            continue;
        LurInsertIndirPrefetch(loop, (Tuple *)c, (int)sym, (int)sym);
    }
}

#include <stddef.h>

extern const unsigned char RegAttrib[];

struct SsaUse { void *sym; class Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
};
struct tagSYM {
    char pad[8];
    unsigned char opcode;           // +8
    char pad2[3];
    RegInfo *info;                  // +0xc
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    volatile unsigned char kind;    // 0xc
    char pad[7];
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    char pad2[0xc];
    tagSYM *reg;                    // 0x28
    char pad3[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
int __fastcall PpSsaIsTailMergeCand(Tuple *a, Tuple *b);

// @ 0x10081ba0 open layout: the profiled build puts the kind-2 path in a cold block; ours evaluates it inline
int __fastcall PpSsaMdSubstWorthIt(Tuple *t, Tuple *other)
{
    Tuple *dst = t->dst;
    int one = 1;
    if (!dst)
        return 0;
    unsigned char kind = dst->kind;
    if (((one << kind) & 6) == 0) {
        if (((one << kind) & 0x60) == 0)
            return 0;
    }
    if (kind == 1) {
        tagSYM *reg = dst->reg;
        if (reg && reg->opcode == 1) {
            if (RegAttrib[reg->info->number * 4] & 4)
                return 0;
            if (dst->prev) {
                unsigned idx = dst->field_14 >> 2;
                if (tls_114cc[idx].count == 1) {
                    Tuple *use = tls_114cc[idx].list->use;
                    if (use->opcode == 0x529) {
                        Tuple *src = use->src;
                        while (src) {
                            Tuple *def;
                            if (!PpSsaFindDef(src, &def))
                                return 0;
                            if (PpSsaIsTailMergeCand(t, def))
                                return 1;
                            src = src->next;
                        }
                        return 0;
                    }
                }
            }
        }
        return 1;
    }
    return 1;
}

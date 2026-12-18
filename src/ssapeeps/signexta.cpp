#include <stddef.h>

extern const unsigned char RegAttrib[];
extern __declspec(thread) int tls_1073c;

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
    Tuple *next;
    unsigned opcode;
    volatile unsigned char kind;
    char pad[3];
    unsigned type;                  // +0x10
    char pad2[0x14];
    tagSYM *reg;                    // +0x28
    char pad3[4];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

int __fastcall PpSsaCanRewrite(Tuple *t);

// @ 0x1019a0e0 open layout: the profiled build moves the rewrite decision into a cold block; our branches fall through differently
int __fastcall PpSsaTrySignExtendA(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    unsigned short ty = (unsigned short)t->type;
    if (ty != 8 && ty != 4)
        return 0;
    Tuple *dst = t->dst;
    if (!dst || dst->kind != 1)
        return 0;
    tagSYM *dr = dst->reg;
    if (!dr || dr->opcode != 1)
        return 0;
    Tuple *src = t->src;
    if (!src || src->kind != 1)
        return 0;
    tagSYM *sr = src->reg;
    if (!sr || sr->opcode != 1)
        return 0;
    if (dr->info->number == 1) {
        if (sr->info->number == 1 || (RegAttrib[sr->info->number * 4] & 4))
            return 0;
        if (!PpSsaCanRewrite(t))
            return 0;
        *out = t;
        return 1;
    }
    return 0;
}

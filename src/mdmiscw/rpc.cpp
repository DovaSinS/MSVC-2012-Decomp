// RPC (remote procedure call) candidate detection in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct RpcSym {
    unsigned bits_0;
    char field_4[4];
    unsigned char byte_8;
    char field_9;
    char field_a[0xc - 0xa];
    void *field_c;
    char field_10[0x18 - 0x10];
    void *field_18;
    char field_1c[0x20 - 0x1c];
    unsigned index_20;
};

int WvmSymIsRPCandidate(tagSYM *sym, unsigned long *out);

// @ 0x101f8810 open other: the original selects kinds 1-4 and an extra case for kind 6
int WvmSymIsRPCandidate(tagSYM *sym, unsigned long *out)
{
    RpcSym *s = (RpcSym *)sym;
    unsigned kind = (s->bits_0 >> 12) & 0x1f;
    if (((1u << kind) & 0x1e) == 0)
        return 0;
    if (s->byte_8 != 3 || !s->field_18)
        return 0;
    RpcSym *p = (RpcSym *)s->field_c;
    if (*(int *)((char *)p + 4) == 0)
        return 0;
    unsigned char b = p->byte_8;
    if (b != 3 && b != 4 && b != 5 && (b != 6 || (p->field_9 & 2)))
        return 0;
    if (out)
        *out = s->index_20;
    return 1;
}

// @ 0x101f8870 open other: the original tail-calls the symbol test for opcode 1 or 2
int WvmTupIsRPCandidate(Tuple *t, unsigned long *out)
{
    unsigned char op = *(unsigned char *)((char *)t + 0xc);
    int ok = 0;
    RpcSym *x = 0;
    if ((1u << op) & 6) {
        x = *(RpcSym **)((char *)t + 0x24);
        if (x->byte_8 == 3) {
            if (x->field_18 == 0)
                ok = 1;
            else if (op == 2)
                ok = 1;
            else if (op == 1) {
                RpcSym *y = (RpcSym *)((RpcSym *)*(void **)((char *)t + 0x24))->field_c;
                if (*(int *)((char *)y + 4) != 0)
                    ok = 1;
            }
        }
    }
    if (ok)
        return WvmSymIsRPCandidate((tagSYM *)x, out);
    return 0;
}

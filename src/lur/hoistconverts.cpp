#include "impl.h"

// Hoist conversion instructions out of a loop when their source is a
// loop-invariant address or a widening that can safely be moved before the
// loop.  The original walks every tuple of the loop, classifies a handful of
// opcodes and consults the induction-variable hash and SSA uses; the rare arms
// were moved into a cold block.
// @ 0x10049d40 open other: the tuple walk and the hoist tests are reconstructed
// but the compiler's block order and register allocation are not byte exact.
void __fastcall LurHoistConverts(tagLOOP *loop)
{
    LurTls *st = &tls_0;
    (void)st;
    Tuple *end = *(Tuple **)((char *)loop + 0x18);

    if (*(unsigned char *)((char *)loop + 0x4c) & 1) {
        // Resume pass: walk the loop's conversion list.
        Tuple *p = *(Tuple **)((char *)loop + 0x14);
        while (p && (void *)p != (void *)end) {
            if (*(unsigned char *)((char *)p + 0xd) & 1) {
                Tuple *use = 0;
                Tuple *found = Tuple::FindUse(p, &use);
                if (found) {
                    if (found->opcode == 0x53d && *(Tuple **)((char *)found + 0x30) == use) {
                        Tuple *u = *(Tuple **)((char *)use + 4);
                        if ((1u << u->kind) & 6) {
                            Tuple *def = *(Tuple **)((char *)u + 0x24);
                            if (*(Tuple **)((char *)def + 0x18)) {
                                if (LurInvariantTree(loop, 1))
                                    LurHoistOpconvertForOpcmp(loop, p, found);
                            }
                        }
                    }
                }
            }
            p = p->next;
        }
        goto finish;
    }

    LurSetIvHashVisited(loop, 1);
    for (Tuple *t = *(Tuple **)((char *)loop + 0x14); t && (void *)t != (void *)end; t = t->next) {
        if (!(*(unsigned char *)((char *)t + 0xd) & 1))
            continue;

        unsigned opcode = t->opcode;
        Tuple *src = *(Tuple **)((char *)t + 0x30);
        if (opcode == 0x510 || opcode == 0x512 || opcode == 0x514) {
            if (!src)
                continue;
            unsigned char sk = src->kind;
            if (((1u << sk) & 6) == 0) {
                // Cold: a register source with the global-register flag.
                Tuple *def = *(Tuple **)((char *)src + 0x28);
                if (def && def->kind == 1) {
                    int reg = *(int *)((char *)def + 0x20);
                    if (RegAttrib[reg] & 4)
                        continue;
                }
            }
            Tuple *addr = *(Tuple **)((char *)src + 0x18);
            if (!addr)
                continue;
            addr = *(Tuple **)((char *)addr + 0x18);
            LurHoistAddr(loop, t, 0);
            (void)addr;
            continue;
        }

        if (*(unsigned char *)((char *)loop + 0x4c) & 2) {
            if (*(Tuple **)((char *)t + 0x2c) != *(Tuple **)((char *)loop + 0x18))
                continue;
            unsigned base = ((*(int *)((char *)t + 0x10)) >> 12) & 0x1f;
            Tuple *rhs = *(Tuple **)((char *)t + 0x30);
            unsigned rbase = ((*(int *)((char *)rhs + 0x10)) >> 12) & 0x1f;
            if (!((1u << base) & 0x1e) || !((1u << rbase) & 0x1e) || base != 1)
                continue;
            if (((*(int *)((char *)t + 0x10)) & 0x1f000) != 0x1000 ||
                ((*(unsigned short *)((char *)t + 0x10)) & 0xfff) != 8 ||
                ((*(unsigned short *)((char *)rhs + 0x10)) & 0xfff) != 4)
                continue;
            Tuple *dst = *(Tuple **)((char *)t + 0x34);
            if (((1u << dst->kind) & 6) == 0)
                continue;
            Tuple *def = *(Tuple **)((char *)dst + 0x24);
            if (!*(Tuple **)((char *)def + 0x18))
                continue;

            Tuple *use = 0;
            Tuple *found = Tuple::FindUse(t, &use);
            if (!found || found->opcode != 0x53d)
                continue;
            Tuple *first = *(Tuple **)((char *)found + 0x30);
            if (first != use) {
                first = *(Tuple **)((char *)first + 4);
                if (((1u << first->kind) & 6) == 0)
                    continue;
                def = *(Tuple **)((char *)first + 0x24);
                if (!*(Tuple **)((char *)def + 0x18))
                    continue;
            }
            if (!LurInvariantTree(loop, 1))
                continue;
            if (LurFindInIvHash(*(Tuple **)((char *)rhs + 0x18),
                                (tagBLOCK *)*(Tuple **)((char *)loop + 0x10), 0, 0))
                LurHoistOpconvertForOpcmp(loop, t, found);
        }
    }

finish:
    LurClearVisited(loop);
    *(int *)((char *)loop + 0x40) = 0;
}

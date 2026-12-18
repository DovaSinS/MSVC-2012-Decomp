// Common-tail merging of flow-graph blocks (fgopt.obj).
#include "decls.h"

// @ 0x100b4e10 open other: full 1418-byte body present (state machine, no goto); instruction selection, register
// allocation and the profile's block order differ byte for byte
int __fastcall FgDoCommonTailMerge(tagFUNC *f, Tuple *a, Tuple *b, unsigned long flags, int *out)
{
    int stage = 0, mode = 0, result = 0, size1 = 0, size2 = 0;
    Tuple *pa = a, *pb = b, *na, *nb, *tmp = nullptr, *label = nullptr;
    Tuple *s1 = nullptr, *s2 = nullptr, *p = nullptr, *q = nullptr;

    if (!tls_dcf4 || FWvmSafe || !tls_dd08) {
        *out = 0;
        return 0;
    }
    if ((*(unsigned *)((char *)f + 0xe4) & 0x4000000) ||
        (*(unsigned *)((char *)f + 0xe8) & 0x60100) ||
        (*(unsigned *)((char *)f + 0xe4) & 0xa81800) ||
        (*(unsigned char *)((char *)f + 0x5c) & 1) ||
        tls_1073c == 1 ||
        (*(unsigned *)((char *)f + 0xe8) & 0x2000000)) {
        *out = 0;
        return 0;
    }

    mode = (*(int *)((char *)f + 0xac) == 0);
    if ((*(unsigned char *)((char *)a + 0xd) & 8) ||
        (*(unsigned char *)((char *)b + 0xd) & 8) ||
        (int)a->opcode <= 0 || (int)a->opcode >= 0x4f5 ||
        (int)b->opcode <= 0 || (int)b->opcode >= 0x4f5) {
        *out = 0;
        return 0;
    }

    s1 = Tuple::FindPrevLabelOrInstrBB(a);
    s2 = Tuple::FindPrevLabelOrInstrBB(b);

    for (;;) {
        switch (stage) {
        case 0:
            na = (Tuple *)((char *)pa + 0x18);
            nb = (Tuple *)((char *)pb + 0x18);
            if (na->kind == 0x1a || na->opcode == 0x59e) { stage = 12; break; }
            if (nb->kind == 0x1a || nb->opcode == 0x59e) { stage = 11; break; }
            if (pa == b || pb == a) { stage = 10; break; }
            stage = 1;
            break;
        case 1:
            if (na->kind == 0xe || na->kind == 0x11) { mode |= 1; stage = 2; break; }
            stage = 2;
            break;
        case 2:
            if (!FgMdInstrsMatch(na, nb)) { stage = 3; break; }
            stage = 4;
            break;
        case 3:
            if (!mode) {
                FgMergeInterferenceInfo((Tuple *)((char *)a + 0x18), (Tuple *)((char *)b + 0x18),
                                        (Tuple *)f, (Tuple *)((char *)f + 0x18), 0);
                label = Tuple::FindOrMakeAnAdjacentLabel((Tuple *)((char *)a + 0x18));
                Tuple::ReplaceBranchTarget((Tuple *)((char *)a + 0x18), label, 0);
                Tuple::RemoveRange(a, (Tuple *)((char *)a + 0x18));
                result = 1;
            }
            stage = 20;
            break;
        case 4:
            if (!FgTailMergeWithoutCheck(a, b)) { stage = 5; break; }
            stage = 20;
            break;
        case 5:
            if (!FgTailMergeWithoutCheck(b, a)) { stage = 6; break; }
            stage = 20;
            break;
        case 6:
            size1 = size2 = 0;
            for (p = a->next; p && p != s1; p = p->next) {
                if (*(unsigned char *)((char *)p + 0xd) & 1)
                    size1 += csize(f, p);
            }
            for (q = b->next; q && q != s2; q = q->next) {
                if (*(unsigned char *)((char *)q + 0xd) & 1)
                    size2 += csize(f, q);
            }
            stage = 7;
            break;
        case 7:
            if (size1 + size2 >= 2 + (tls_dd08 ? 0x12 : 0x2)) { stage = 20; break; }
            stage = 8;
            break;
        case 8:
            if (tls_1077c) { PogoFgFixMerge(a, b, (Tuple *)f, (Tuple *)((char *)f + 0x18), s1); stage = 20; break; }
            FgMergeInterferenceInfo((Tuple *)((char *)a + 0x18), (Tuple *)((char *)b + 0x18),
                                    (Tuple *)f, (Tuple *)((char *)f + 0x18), 0);
            label = Tuple::FindOrMakeAnAdjacentLabel((Tuple *)((char *)a + 0x18));
            Tuple::ReplaceBranchTarget((Tuple *)((char *)a + 0x18), label, 0);
            Tuple::RemoveRange(a, (Tuple *)((char *)a + 0x18));
            stage = 20;
            break;
        case 10:
        case 11:
        case 12:
            FgRelocateLabelsForMerge(a, b, (Tuple *)f, (Tuple *)((char *)f + 0x18), flags, 1);
            FgRemoveDeadRelocatedLabels();
            stage = 20;
            break;
        case 13:
            FgRemoveDeadCodeAfterBranchOrReturn(f, a);
            stage = 20;
            break;
        case 20:
            if (!Tuple::FindAnAdjacentLabel(a))
                PogoOptExtendCodesegAfterTuple(a);
            *out = result;
            (void)p;
            (void)q;
            return result;
        default:
            stage = 20;
            break;
        }
    }
}

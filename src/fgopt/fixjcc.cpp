// Fixing conditional branches whose target is another conditional branch.
#include "fgopt_local.h"

#pragma pack(1)
struct UnalignedJccPtr { char pad[0x37]; unsigned char byte; };
#pragma pack()

// @ 0x100b4240 open schedule: complete body; profile-chosen block order and register choices are not proved
int __fastcall FgFixJccToJcc(Tuple *t)
{
    if (tls_123f4 || tls_1073c == 1)
        return 0;

    Tuple *b = (Tuple *)((Tuple *)t->src)->field_24;
    b = ((UnalignedJccPtr *)b)->byte ? (Tuple *)((UnalignedJccPtr *)b)->byte : nullptr;
    Tuple *p = b;
    while (p && !(p->flags & 1))
        p = p->next;
    if (!p || p->kind != 0x11 || !p->field_3c || p == t)
        return 0;

    unsigned cc = t->condition & 0x1f;
    unsigned bit = 1u << (p->condition & 0x1f);
    if (TupCCExclude[cc] & bit)
        return 0;

    Tuple *label = nullptr;
    int count = 4;
    Tuple *cur = p;
    while (cur) {
        if (cur->kind == 0x11 && cur->field_3c && cur != t) {
            unsigned c2 = cur->condition & 0x1f;
            if (TupCCChain[c2] & (1u << cc)) {
                if (!Tuple::HasBranchLabel(cur))
                    return 0;
                Tuple *q = (Tuple *)((Tuple *)cur->src)->field_24;
                q = (Tuple *)((UnalignedJccPtr *)q)->byte;
                label = q;
                cur = Tuple::FindNextInstr(cur);
                if (--count == 0)
                    cur = nullptr;
                continue;
            }
        }
        break;
    }
    if (!label)
        return 0;
    if ((int)label == tls_dc68)
        return 0;
    if (tls_1073c == 2) {
        PogoFgFixJccToJcc(t, label, 0);
    } else {
        Tuple::ReplaceBranchTarget(t, label, 0);
        tls_dc68 = (int)label;
        tls_dc64 = (int)t;
    }
    return count > 0 ? 1 : 0;
}

void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag);

void __fastcall FgSimpleFoldCmps(tagFUNC *f);

// Deleting the layout arcs of a call-graph node's first block.
struct tagCOMPARC {
    char field_0[0x14];
    tagCOMPARC *next;
};

struct PGDInfo {
    char field_0[0x3c];
    tagCOMPARC *arc;
};

void __fastcall PogoLayoutUnlinkArc(tagCOMPARC *arc);
void __fastcall PogoLayoutFreeArc(tagCOMPARC *arc);

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    PGDInfo *pgd;
};
#pragma pack(pop)

// @ 0x10218b90 open other: the original reuses esi as the single loop pointer throughout, with the loop test at the bottom jumping back to `mov ecx, esi`; the build carries a second pointer in edi and duplicates the unlink/free calls
void __fastcall PogoPrepDeleteLayoutArcs(tagCALLGRAPHNODE *node)
{
    tagCOMPARC *arc = node->pgd->arc;
    if (!arc)
        return;
    tagCOMPARC *head = arc->next;
    if (!head)
        return;
    tagCOMPARC *next = head->next;
    PogoLayoutUnlinkArc(head);
    PogoLayoutFreeArc(head);
    for (arc = next; arc; arc = arc->next) {
        next = arc->next;
        PogoLayoutUnlinkArc(arc);
        PogoLayoutFreeArc(arc);
    }
}

// Pogo layout's pool of free arcs: a singly linked free list.
struct tagCOMPARC {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagCOMPARC *next;                               // 0x10
};

tagCOMPARC *g_103fa224;                             // head of the free list

// @ 0x10212620 exact
void __fastcall PogoLayoutFreeArc(tagCOMPARC *arc)
{
    arc->next = g_103fa224;
    g_103fa224 = arc;
}

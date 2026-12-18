// Case-list removal.
#include "fleet/tuple_s045.h"

struct CaseHeader {
    int pad[0x10];
    Tuple *head;
};

// @ 0x101e78b0 open other: this compiler strength-reduces the `while (p->next != t) p = p->next;` loop into a pointer-to-pointer walk (lea eax,[edx+4] / cmp [eax],ecx). The original keeps p in edx and loads next with mov eax,[edx+4]. No /O or ltcg setting changed it.
void __fastcall Tuple::RemoveCaseList(Tuple *t)
{
    CaseHeader *h = (CaseHeader *)t->block;
    Tuple *p = h->head;
    if (p == t)
        h->head = t->next;
    else {
        while (p->next != t)
            p = p->next;
        p->next = t->next;
    }
    Tuple::Free(t);
}

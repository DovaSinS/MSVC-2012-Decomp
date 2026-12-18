// Raising the priority of the lifetime that holds a value, so it keeps its register.
#include "tuple.h"

extern __declspec(thread) unsigned char tls_state[0x11400];

struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;       // +0
    void *field_4;               // +4
    char pad[0x44];
    int priority;                // +0x48
};

// @ 0x10185150 open layout: the profile moves the priority-search and list-relink blocks out of line; the plain build keeps them in one flow
void __fastcall NColMdAdjustPriority(tagNCOLLIFETIME **list, unsigned count)
{
    if (!count)
        return;
    unsigned char *st = *(unsigned char **)(tls_state + 0xdccc);
    if (*(unsigned char *)(st + 0xe4) & 0x80)
        return;
    tagNCOLLIFETIME *best = list[2], *prev = 0, *cur = best;
    int top = 1;
    while (cur && cur->priority > top) {
        top = cur->priority;
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
        return;
    top <<= 4;
    tagNCOLLIFETIME *owner = *(tagNCOLLIFETIME **)((char *)cur + 0xc);
    if (!owner)
        return;
    void *sym = *(void **)((char *)owner + 4);
    if ((*(unsigned char *)((char *)sym + 9) & 2) || owner->priority <= top) {
        prev = owner;
        cur = *(tagNCOLLIFETIME **)((char *)owner + 0xc);
    }
    if (!prev)
        return;
    prev->next = *(tagNCOLLIFETIME **)list;
    *(tagNCOLLIFETIME **)list = cur;
}

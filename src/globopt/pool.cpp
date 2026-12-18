// The global optimiser's pooled list of (tuple, node) pairs.
struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *node;
};

extern __declspec(thread) tagGOPTLIST *tls_de70;         // the free list of pooled nodes

void __fastcall GoptListAlloc();
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10161970 exact
void __fastcall GoptListAlloc()
{
    tagGOPTLIST *block = (tagGOPTLIST *)getmem(6, 0xff8);
    tls_de70 = block;
    tagGOPTLIST *p = block;
    tagGOPTLIST *end = (tagGOPTLIST *)((char *)block + 0xfe0);
    while (p < end) {
        p->next = (tagGOPTLIST *)((char *)p + 0x10);
        p = p->next;
    }
    p->next = 0;
}

// @ 0x1015f420 open layout: the original falls into the main body and moves the null case to a cold block; ours inverts the branch and shrink-wraps the `and [edx], 0`
tagGOPTLIST *__fastcall GoptListPop(tagGOPTLIST *list, void **item)
{
    if (!list) {
        *item = 0;
        return 0;
    }
    *item = list->node;
    tagGOPTLIST *rest = list->next;
    list->next = tls_de70;
    tls_de70 = list;
    return rest;
}

// @ 0x1010e160 open regalloc: the original keeps last in edx and next in eax in the scan loop; ours keeps both in eax and differs by a mov and two bytes
void __fastcall GoptListFree(tagGOPTLIST **list)
{
    tagGOPTLIST *last = *list;
    if (!last)
        return;
    tagGOPTLIST *next;
    while ((next = last->next) != 0)
        last = next;
    last->next = tls_de70;
    tls_de70 = *list;
    *list = 0;
}

// @ 0x10160f90 forced 0,2,1
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item)
{
    if (!tls_de70)
        GoptListAlloc();
    tagGOPTLIST *node = tls_de70;
    tls_de70 = node->next;
    node->next = list;
    node->node = item;
    return node;
}

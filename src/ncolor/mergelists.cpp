// Merge a sorted list of tup numbers into another, copying each node as it is inserted.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

void *getmem(unsigned size, unsigned alignment);

// @ 0x10187560 open layout: the original has two copies of the getmem/insert block (one for the middle-of-list case and one for the append case) and rotates the loop so the null test is shared; the build merges them into one block and tests edi only once at entry
void NColMergeLists(tagNCOLTUPNUMLIST **head, tagNCOLTUPNUMLIST *b)
{
    if (!b)
        return;
    tagNCOLTUPNUMLIST **p = head;
    while (*p) {
        if (b->num <= (*p)->num) {
            tagNCOLTUPNUMLIST *n = (tagNCOLTUPNUMLIST *)getmem(8, 8);
            n->num = b->num;
            n->next = *p;
            *p = n;
            p = &n->next;
            b = b->next;
            if (!b)
                return;
        } else {
            p = &(*p)->next;
        }
    }
    *p = b;
}

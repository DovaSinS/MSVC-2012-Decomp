// Global data-flow: generate the alias sets for one bit position.
struct tagBV {
    unsigned word;               // +0
    unsigned lo;                 // +4
    unsigned hi;                 // +8
    tagBV *next;                 // +0xc
};

tagBV *__fastcall SbvAlloc(tagBV *like);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvFreeNode(tagBV **head, tagBV *node);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// Merge src into dst with the given operation; allocate a word when needed.
static __forceinline void MergeBv(tagBV **dst, tagBV *src, int invert)
{
    tagBV **link = dst;
    while (src) {
        unsigned word = src->word;
        while (*link && (*link)->word < word)
            link = &(*link)->next;
        if (!*link || (*link)->word != word) {
            if (invert) {
                src = src->next;
                continue;
            }
            tagBV *fresh = SbvAlloc(src);
            fresh->word = word;
            fresh->next = *link;
            *link = fresh;
        }
        if (invert) {
            (*link)->lo &= ~src->lo;
            (*link)->hi &= ~src->hi;
        } else {
            (*link)->lo |= src->lo;
            (*link)->hi |= src->hi;
        }
        src = src->next;
        if (src)
            link = &(*link)->next;
    }
}

// @ 0x1017cb20 open regalloc: the four bit-vector walks are register-allocated differently and the profile moves several allocation paths into cold blocks
void __fastcall GdfGenAliases(unsigned index)
{
    unsigned char *tls = tls_0;
    tagBV ***gen = *(tagBV ****)(tls + 0xe29c) + index;
    tagBV *src = **gen;

    tagBV **dest = (tagBV **)(tls + 0xdd54);
    if (!*dest)
        return;

    // OR the generated bits into the result.
    MergeBv(dest, src, 0);

    // AND NOT the killed bits.
    tagBV **killed = (tagBV **)(tls + 0xdd58);
    MergeBv(dest, *killed, 1);

    // OR the second generated set, allocating words as needed.
    tagBV **sec = (tagBV **)(tls + 0xdd60);
    MergeBv(dest, *sec, 0);

    // AND NOT the second killed set.
    tagBV **killed2 = (tagBV **)(tls + 0xdd5c);
    MergeBv(dest, *killed2, 1);

}

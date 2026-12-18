// Taking a warning record from the free list, or allocating a new one.
char *__fastcall getmem(unsigned pool, unsigned size);

struct tagINL_WARNING {
    tagINL_WARNING *next;
    char pad_4[0x20 - 4];
};
extern __declspec(thread) tagINL_WARNING *tls_ebb0;
extern __declspec(thread) tagINL_WARNING *tls_eba8;
// Volatile keeps the store to this slot after the pop of edi, as the original has it.
extern __declspec(thread) tagINL_WARNING ** volatile tls_ebac;

// @ 0x10196440 forced 0,1,3,2
tagINL_WARNING *__fastcall InlAllocWarning()
{
    tagINL_WARNING *w = tls_ebb0;
    if (!w)
        w = (tagINL_WARNING *)getmem(8, 0x20);
    else
        tls_ebb0 = w->next;
    return w;
}

// @ 0x1019ddb0 forced 0,2,1
void __fastcall InlFreeAllWarnings(tagINL_WARNING *w, tagINL_WARNING **out)
{
    tagINL_WARNING *cur = tls_eba8;
    while (cur) {
        tagINL_WARNING *next = cur->next;
        cur->next = tls_ebb0;
        tls_ebb0 = cur;
        cur = next;
    }
    tls_eba8 = w;
    tls_ebac = out;
}

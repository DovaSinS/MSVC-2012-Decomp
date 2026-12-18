// Interference: the list of symbols whose value is shared (CSE).
struct tagSYM;

struct ItfSymNode {
    ItfSymNode *next;               // 0x00
    tagSYM *sym;                    // 0x04
};

extern __declspec(thread) ItfSymNode *tls_ecb8;     // head of the list
extern __declspec(thread) ItfSymNode *tls_ecbc;     // first node ever added
extern __declspec(thread) ItfSymNode *tls_ecc0;     // free nodes

char *__fastcall getmem(unsigned kind, unsigned size);

// @ 0x10191780 forced 0,1,3,4,5,2
void __fastcall ItfCSEAddSymValued(tagSYM *sym)
{
    ItfSymNode *node = tls_ecc0;
    if (node)
        tls_ecc0 = node->next;
    else
        node = (ItfSymNode *)getmem(8, 8);
    if (!tls_ecbc)
        tls_ecbc = node;
    node->sym = sym;
    node->next = tls_ecb8;
    tls_ecb8 = node;
}

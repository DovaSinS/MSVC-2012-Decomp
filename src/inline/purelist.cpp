// Adding an inlined pure function to the per-thread local list.
struct tagSYMBOL;

char *__fastcall getmem(unsigned pool, unsigned size);

extern __declspec(thread) void *tls_eba4;

struct PureFunctionNode {
    PureFunctionNode *next;
    tagSYMBOL *sym;
};

// @ 0x1019c6a0 exact
void __fastcall InlAddToLocalInlinedPureFunctionList(tagSYMBOL *s)
{
    PureFunctionNode *node = (PureFunctionNode *)getmem(8, 8);
    node->sym = s;
    node->next = (PureFunctionNode *)tls_eba4;
    tls_eba4 = node;
}

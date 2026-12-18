// Block nesting state, indexed by the nesting depth stored in a tuple.
#include "fleet/tuple_s062.h"

struct tagBLKNEST;

extern __declspec(thread) tagBLKNEST **tls_11574;    // per-thread array of block-nesting nodes

// @ 0x101de6e0 exact
tagBLKNEST *__fastcall OtlGetBlkNestNode(Tuple *t)
{
    return tls_11574[(unsigned short)t->field_24];
}

struct tagBLKNEST {
    tagBLKNEST *next;
    tagBLKNEST *child;
    char pad_8[8];
    Tuple *field_10;
    Tuple *field_14;
};

// @ 0x101de560 exact
void __fastcall OtlFillBlkNestLookup(tagBLKNEST *node)
{
    do {
        tls_11574[(unsigned short)node->field_10->field_24] = node;
        tls_11574[(unsigned short)node->field_14->field_24] = node;
        if (node->child)
            OtlFillBlkNestLookup(node->child);
        node = node->next;
    } while (node);
}

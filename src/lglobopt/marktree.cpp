// Marking the use count of the source of a tree of tuples.
#include "tuple.h"

extern const unsigned long RegAttrib[];            // ?RegAttrib@@3QBKB
extern __declspec(thread) int tls_index;

struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;                           // +8
    char pad_9[0x20 - 9];
    int reg;                                       // +0x20, an index into RegAttrib
};

struct DUEntry {
    int field_0;
    int count;                                     // +4
    char pad_8[4];
};

struct DUHead {
    char pad_0[8];
    DUEntry *entries;                              // +8
};
extern __declspec(thread) DUHead tls_ed04;         // at +0xed04 of the thread block

struct tagTUPLIST;

// @ 0x101a7fd0 open layout: the original keeps the constant one in esi, splits the two mask tests with the second in the cold area, and emits the TLS displacement as add eax,8 / [eax+0xed04]
void __fastcall LgoMarkTreeRecurseSrc(Tuple *a, Tuple *b, tagTUPLIST **list)
{
    unsigned char kind = b->kind;
    unsigned one = 1;
    if (((one << kind) & 6) == 0) {
        if (((one << kind) & 0x60) == 0)
            return;
    } else {
        if (kind != 1)
            return;
        SrcInfo *info = (SrcInfo *)b->reg;
        if (!info || info->byte8 != kind)
            return;
        if (RegAttrib[info->reg] & 4)
            return;
    }
    unsigned idx = (unsigned)b->field_14 >> 2;
    if (idx)
        --tls_ed04.entries[idx].count;
}

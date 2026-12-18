// Freeing the unroller's modified-block list (lur.obj).
#include "lur.h"

struct ModNode {
    ModNode *next;                                     // 0x0
    Tuple *block;                                      // 0x4
};
struct LurModList { char pad_0[0x5c]; ModNode *list; };
struct BlockFlag { char pad_0[0x1c]; int field_1c; };

// @ 0x1015b390 exact
void __fastcall LurFreeModifiedList(tagLOOP *loop)
{
    LurModList *lur = (LurModList *)loop->lur;
    if (!lur)
        return;
    ModNode *node = lur->list;
    while (node) {
        ((BlockFlag *)node->block)->field_1c &= 0xfffffeff;
        Tuple::Free(node->block);
        node = node->next;
    }
    ((LurModList *)loop->lur)->list =
        (ModNode *)((int)((LurModList *)loop->lur)->list & (int)node);
}

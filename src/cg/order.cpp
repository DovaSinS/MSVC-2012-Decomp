// The back link points at the slot containing this node, including the list head.
#include "cg.h"

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
tagCALLGRAPHNODE *CgAllocNode();

// @ 0x100ee610 exact
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *symbol, int)
{
    tagCALLGRAPHNODE *node = CgAllocNode();
    node->symbol = symbol;
    symbol->node = node;
    node->next = CGnodes.value;
    CGnodes.value = node;
    return node;
}

// @ 0x10197330 exact
void CgAddToOrderList(tagSYMBOL *symbol)
{
    if (symbol->flags & 0x20) {
        tagCALLGRAPHNODE *node = symbol->node;
        node->orderNext = EntryOrderList.value;
        node->orderLink = &EntryOrderList.value;
        if (EntryOrderList.value)
            EntryOrderList.value->orderLink = &node->orderNext;
        EntryOrderList.value = node;
    }
}

// @ 0x10118590 forced 0,3,1,2
void CgRemoveFromOrderList(tagCALLGRAPHNODE *node)
{
    if (node->orderLink) {
        *node->orderLink = node->orderNext;
        if (node->orderNext)
            node->orderNext->orderLink = node->orderLink;
    }
    node->orderNext = 0;
    node->orderLink = 0;
}

// @ 0x101993f0 forced 0,1,2,4,5,3
void CgReverseOrderList()
{
    tagCALLGRAPHNODE *node = EntryOrderList.value;
    tagCALLGRAPHNODE *head = 0;
    while (node) {
        tagCALLGRAPHNODE *next = node->orderNext;
        node->orderNext = head;
        if (next)
            node->orderLink = &next->orderNext;
        else
            node->orderLink = &EntryOrderList.value;
        head = node;
        node = next;
    }
    EntryOrderList.value = head;
}

// @ 0x1013ac00 open frame: the original reserves an extra stack word with push ecx and releases it with pop ecx around the saved registers
tagCALLGRAPHEDGE *CgAddCallEdge(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, unsigned position)
{
    tagCALLGRAPHEDGE *edge = CgAddCallEdgeInteral(caller, callee, 0);
    if (edge)
        CgAddCallSite(edge, callee, position);
    return edge;
}

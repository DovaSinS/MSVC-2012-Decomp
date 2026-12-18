// Copying the case-node lists the switch lowering builds.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    int f8;                 // +8
    int fc;                 // +c
    int f10;                // +10
    int f14;                // +14
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};

// @ 0x10166540 exact
casenode_st *SwCaseIndex(casenode_st *node, long index)
{
    while (index--)
        node = node->next;
    return node;
}

// @ 0x101e6420 exact
casenode_st *SwCopyNodeList(casenode_st *list, Tuple *t)
{
    casenode_st *tail = (casenode_st *)getmem(8, sizeof(casenode_st));
    tail->f10 = 0;
    tail->f14 = 0;
    tail->f8 = 0;
    tail->fc = 0;
    tail->prev = 0;
    tail->next = list;
    tail->t = t;
    casenode_st *result = tail;
    casenode_st *cur = list;
    while (cur) {
        casenode_st *node = (casenode_st *)getmem(8, sizeof(casenode_st));
        tail->next = node;
        node->prev = tail;
        tail = tail->next;
        *tail = *cur;
        cur = cur->next;
    }
    tail->next = 0;
    return result;
}

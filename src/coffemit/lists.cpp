// build: /Ob1 /Oi
#include "coffemit.h"
#include <string.h>

class Tuple;
struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};
struct tagSYMKEYLIST {
    tagSYMKEYLIST *next;
    unsigned long key;
};
struct tagCOFF_SYM;
char *getmem(unsigned, unsigned);

template<class T>
void MscListUnlink(T *item, T **head, T *prev)
{
    T *next = item->next;
    if (prev)
        prev->next = next;
    else
        *head = next;
    item->next = 0;
}

// @ 0x100f6660 forced 0,2,3,1
template void MscListUnlink(tagTUPLIST *, tagTUPLIST **, tagTUPLIST *);

template<class T>
void MscListUnlink(T *item, T **head)
{
    T *prev = 0;
    for (T *p = *head; p != item; p = p->next)
        prev = p;
    MscListUnlink(item, head, prev);
}

// @ 0x100f6640 forced 0,2,3,1
template void MscListUnlink(tagTUPLIST *, tagTUPLIST **);

template<class T>
void MscListFreeList(T *list, T **freeList)
{
    T *p = list;
    T *tail;
    do {
        tail = p;
        p = p->next;
    } while (p);
    tail->next = *freeList;
    *freeList = list;
}

// @ 0x100f7710 exact
template void MscListFreeList(tagSYMKEYLIST *, tagSYMKEYLIST **);

// These two instantiations always allocate from the COFF pool.
template<class T>
T *MscListNew(int, T **freeList)
{
    T *node;
    if (freeList && *freeList) {
        node = *freeList;
        *freeList = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(10, sizeof(T));
    }
    return node;
}

typedef BTree<10, tagCOFF_PHYSSECT>::BNodeStack SectionStack;
typedef BTree<10, tagCOFF_SYM>::BNodeStack SymbolStack;
// @ 0x100f6610 open frame: the build saves edi only when reusing a node, while the original saves it on entry
template SectionStack *MscListNew(int, SectionStack **);
// @ 0x100f6e50 open frame: the build saves edi only when clearing a node and places the allocation path last
template SymbolStack *MscListNew(int, SymbolStack **);

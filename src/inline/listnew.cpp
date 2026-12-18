// Taking a list node from the free list, or allocating a new one.
char *__fastcall getmem(unsigned pool, unsigned size);

struct tagSYMLIST { tagSYMLIST *next; void *field_4; };
struct tagTUPLIST { tagTUPLIST *next; void *field_4; };

// @ 0x1007b7b0 forced 0,1,3,4,2
template<class T>
T *__fastcall MscListNew(int pool, T **freeList)
{
    T *node;
    if (freeList && (node = *freeList) != 0) {
        *freeList = node->next;
        node->next = 0;
        node->field_4 = 0;
    } else {
        node = (T *)getmem(pool, 8);
    }
    return node;
}

template tagSYMLIST *__fastcall MscListNew<tagSYMLIST>(int, tagSYMLIST **);
template tagTUPLIST *__fastcall MscListNew<tagTUPLIST>(int, tagTUPLIST **);

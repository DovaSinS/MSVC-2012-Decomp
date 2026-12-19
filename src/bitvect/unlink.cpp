#include "storage.h"

// @ 0x1009e940 forced 0,1,2,3,5,6,7,8,9,10,12,4,11
void SbvFreeRemaining(tagBV *bv, tagSBV *first)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != first)
        prev = prev->next;
    if (prev)
        prev->next = 0;
    else
        bv->head = 0;

    tagSBV *last = first;
    while (last->next)
        last = last->next;
    if (tls_450.first[pool])
        tls_450.last[pool]->next = first;
    else
        tls_450.first[pool] = first;
    tls_450.last[pool] = last;
}

// @ 0x1009e9b0 forced 0,1,2,3,5,6,7,9,4,8
void SbvFreeNode(tagBV *bv, tagSBV *node)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        bv->head = node->next;

    node->next = 0;
    if (tls_450.first[pool])
        tls_450.last[pool]->next = node;
    else
        tls_450.first[pool] = node;
    tls_450.last[pool] = node;
}

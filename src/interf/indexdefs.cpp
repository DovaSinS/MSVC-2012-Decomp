// Allocating a PAS reference-definition list node.
struct tagBV;
struct tagBLOCK;
struct tagPASRDLIST {
    tagPASRDLIST *next;                                 // +0
    unsigned field_4;                                   // +4
    tagBV *field_8;                                     // +8
    tagBLOCK *field_c;                                  // +0xc
    unsigned char pad[4];                               // +0x10
    unsigned field_14;                                  // +0x14
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10180f70 forced 0,2,1; frame align pad
tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned a, tagBV *b, tagBLOCK *c, tagPASRDLIST *d, int e)
{
    tagPASRDLIST *p = (tagPASRDLIST *)getmem(8, 0x18);
    p->next = d;
    p->field_4 = a;
    p->field_8 = b;
    p->field_c = c;
    if (!e)
        return p;
    p->field_14 |= 1;
    return p;
}

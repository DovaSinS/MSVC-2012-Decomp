// COFF object-file emission (coffemit.obj).
#include "coffemit.h"

struct tagSYMBOL;
struct SymNode { SymNode* next; tagSYMBOL* sym; };
struct DATABUF { char field_0[0x20]; SymNode* head; };

char* __fastcall getmem(unsigned pool, unsigned size);

// @ 0x101b65e0 exact
int CoffGetFileNameLength(void* a)
{
    char* s = ((CoffHdr**)((char*)a+0xc))[0]->name;
    char* p = s + 1;
    char* q = s;
    while (*q++)
        ;
    return q - p;
}

// @ 0x101b6540 exact
void __fastcall CoffAppendSymbolToDataBuf(DATABUF* buf, tagSYMBOL* sym)
{
    SymNode* n = (SymNode*)getmem(4, 8);
    n->sym = sym;
    if (buf->head)
        n->next = buf->head;
    buf->head = n;
}

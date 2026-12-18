// COFF object-file emission (coffemit.obj).
#include "coffemit.h"

struct tagSYMBOL;
struct SymNode { SymNode* next; tagSYMBOL* sym; };
class SymbolEmission {
    friend struct DATABUF;
    static int CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
};

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long address;
    unsigned long symbolIndex;
    unsigned short type;
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    unsigned used;
    unsigned capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION entries[1];
};
tagCOFF_RELOC *CoffGetNextRelocCommon(tagCOFF_RELOC *);

struct DATABUF {
    char field_0[0x10];
    tagCOFF_RELOC *relocations;
    char field_14[8];
    tagSYMBOL *symbol;
    SymNode *head;
    _IMAGE_RELOCATION *CoffGetNextReloc();
    bool operator<(const DATABUF &other) const;
};

// @ 0x1011a5d0 exact
_IMAGE_RELOCATION *DATABUF::CoffGetNextReloc()
{
    relocations = CoffGetNextRelocCommon(relocations);
    return &relocations->entries[relocations->used - 1];
}

// @ 0x101a7120 forced reg t129 eax
bool DATABUF::operator<(const DATABUF &other) const
{
    return SymbolEmission::CompareSymOrderInternal(symbol, other.symbol) == -1;
}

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

// msil.obj: MSIL branches, RVA mapping and stack copying.
#include "tuple.h"

struct tagCILMETASCOPE {
    void *field_0;
    void *field_4;
    void *field_8;
};
struct tagLABELOFFSETLIST;
struct RVAMapStruct {
    int field_0;
    unsigned rva;
    char rest[0x18];
};
struct ImageSectionHeader {
    int field_0[3];
    unsigned field_c;
    int field_10;
    unsigned virtAddr;
};

extern RVAMapStruct *g_103fa16c;
extern int g_103fa170;
extern int tls_index;

Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
int __fastcall MSILRvaToSection(void *, void *, void *, unsigned, void **);

typedef void (__fastcall *PFN)(Tuple *, Tuple *);

// @ 0x101fda40 open regalloc: the original keeps the base in eax and the found index in edx, the build uses edi/eax
RVAMapStruct *__fastcall MSILGetRvaMapElem(unsigned long rva)
{
    RVAMapStruct *base = g_103fa16c;
    int found = -1, i = 0;
    for (; i < g_103fa170; ++i) {
        unsigned here = base[i].rva;
        if (here > rva || here == 0)
            break;
        found = i;
    }
    return (RVAMapStruct *)((char *)base + found * 0x20);
}

// @ 0x101fa400 exact
void __fastcall MSILBranch(Tuple *t, Tuple *where, unsigned off, tagLABELOFFSETLIST *list)
{
    unsigned saved = *(unsigned *)((char *)t + 0x28);
    Tuple::Free(t);
    Tuple *label = MSILGetTargetLabel(list, off + saved);
    Tuple::MakeBranch(0x547, 0, label, 0, 0, (PFN)&Tuple::InsertBefore, where);
}

// @ 0x102009a0 open schedule: the build moves scope into esi later and pushes that instead of the incoming ecx
void *__fastcall MSILRvaToVa(tagCILMETASCOPE *scope, unsigned long rva)
{
    tagCILMETASCOPE *s = scope;
    ImageSectionHeader *section;
    if (MSILRvaToSection(s->field_8, s->field_4, scope, rva, (void **)&section) < 0)
        return 0;
    return (char *)s->field_0 + (section->virtAddr - section->field_c) + rva;
}

// @ 0x101fc760 open schedule: the build hoists the empty-list test ahead of push edi and splits the return path
Tuple *__fastcall MSILCopyStack(Tuple *list)
{
    if (!list)
        return 0;
    Tuple *first = Tuple::Copy(list, 0);
    Tuple *cur = first;
    for (Tuple *p = list; p; p = p->prev) {
        Tuple *c = Tuple::Copy(p, 0);
        cur->prev = c;
        cur = c;
    }
    return first;
}

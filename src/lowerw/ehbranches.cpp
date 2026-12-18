// Finalizing exception-handling branches after lowering.
#include "fleet/lowerw_s007.h"

extern "C" Tuple *__fastcall FindNextInstr(Tuple *);
extern "C" unsigned __fastcall MapOpcode(unsigned);
extern "C" Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *);
extern "C" Tuple *__fastcall MakeLabel(Tuple *);
extern "C" Tuple *__fastcall MakeBranch(unsigned, Tuple *, void *, void *, void *, void *);
extern "C" void __fastcall InsertAfter(Tuple *, Tuple *);
extern "C" void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
extern "C" void __fastcall InvertCBranch(Tuple *);
extern "C" int tls_index;
extern "C" __declspec(thread) void *tls_dcbc;
extern "C" __declspec(thread) void *tls_dcb0;
extern "C" __declspec(thread) void *tls_dccc;

// @ 0x101b36f0 open layout: most of the body lives in the cold area; the compiler must place those blocks
// exactly as the profile did, and the direct TLS reads cannot be reproduced by __declspec(thread) access.
void __fastcall WvmFinLoEhBranches(Tuple *t)
{
    unsigned op = t->opcode;
    if (op == 0x547) {
        t->opcode = MapOpcode(0x627);
        return;
    }

    void *region = *(void **)((char *)t + 0x30);
    void *eh = *(void **)((char *)region + 0x24);
    Tuple *next = FindNextInstr((Tuple *)*(void **)((char *)eh + 0x37));
    if (!next)
        return;
    if (*(unsigned *)((char *)t + 0x2c) == *(unsigned *)((char *)next + 0x2c))
        return;

    if (t->kind == 0x11) {
        if (*(unsigned *)((char *)t + 0x3c) == 0 && op == 0x627)
            t->opcode = MapOpcode(0x6ae);
        return;
    }

    if (op == 0x54d)
        return;
    if (op <= 0x5bb || op >= 0x71d || op == 0x63f || op == 0x6ae || op == 0x6af) {
        if (op != 0x66f) {
            InvertCBranch(t);
            unsigned short line = *(unsigned short *)((char *)t + 0x20);
            tls_dcbc = (void *)(unsigned long)line;
            if (line) {
                void *func = *(void **)((char *)tls_dccc);
                tls_dcb0 = (void *)((char *)func + *(unsigned *)((char *)func + 0x48) + line);
            }
            Tuple *branch = MakeBranch(0x6ae, t, 0, 0, 0, 0);
            Tuple *label = FindOrMakeAnAdjacentLabel(branch);
            ReplaceBranchTarget(t, label, 1);
            return;
        }
    }

    Tuple *p = t->prev;
    while (p) {
        if (p->opcode == 0x66f)
            break;
        p = p->prev;
    }
    if (!p)
        return;

    unsigned short line = *(unsigned short *)((char *)p + 0x20);
    tls_dcbc = (void *)(unsigned long)line;
    if (line) {
        void *func = *(void **)((char *)tls_dccc);
        tls_dcb0 = (void *)((char *)func + *(unsigned *)((char *)func + 0x48) + line);
    }
    Tuple *br = FindOrMakeAnAdjacentLabel((Tuple *)*(void **)((char *)p + 0x18));
    Tuple *j = MakeBranch(0x547, p, 0, 0, 0, 0);
    InsertAfter(j, br);

    line = *(unsigned short *)((char *)t + 0x20);
    tls_dcbc = (void *)(unsigned long)line;
    if (line) {
        void *func = *(void **)((char *)tls_dccc);
        tls_dcb0 = (void *)((char *)func + *(unsigned *)((char *)func + 0x48) + line);
    }
    Tuple *lab = MakeLabel(0);
    InsertAfter(br, lab);
    void *end = *(void **)((char *)region + 0x37);
    MakeBranch(0x6ae, (Tuple *)end, 0, 0, lab, 0);
    ReplaceBranchTarget(j, lab, 1);
}

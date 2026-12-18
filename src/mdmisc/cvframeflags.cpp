// Frame procedure flags for the CV emitter.
struct CvRoot {
    char gap_74[0x74];
    void *first;                                    // +0x74
    void *second;                                   // +0x78
};
struct CvTls {
    char gap_dccc[0xdccc];
    CvRoot *root;                                   // +0xdccc
};
extern __declspec(thread) CvTls tls_0;
struct CvNode { char gap[0x20]; int kind; };

// @ 0x101191a0 open other: flag blocks are emitted after the return in the original, and its TLS-index reference is absolute where this build has a reloc
long __fastcall MdmCvFrameProcFlags()
{
    unsigned long flags = 0;
    CvRoot *root = tls_0.root;
    CvNode *a = (CvNode *)root->first;
    if (!a)
        flags |= 0x4000;
    else if (a->kind == 5)
        flags |= 0x10000;
    else if (a->kind == 6)
        flags = 0x8000;
    else
        flags = 0xc000;

    CvNode *b = (CvNode *)root->second;
    if (!b)
        flags |= 0x10000;
    else if (b->kind == 5)
        flags |= 0x30000;
    else if (b->kind == 6)
        flags |= 0x20000;
    else
        flags |= 0x30000;
    return flags;
}

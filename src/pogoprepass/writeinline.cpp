// Writing the list of inlined functions for a call-graph node.
extern "C" {
    __declspec(dllimport) unsigned __stdcall PogoDbLookupId(const void *key, unsigned flags, unsigned hint);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlineesStart(unsigned id, unsigned short count);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlinee(unsigned short id);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlineesEnd();
}

struct tagPOGODATASET {
    char field_0[0x3c];
    unsigned short *inlinees;
};

struct tagCALLGRAPHNODE {
    char field_0[4];
    void *field_4;
};

// @ 0x1021ac30 open other: the original keeps the list pointer in esi and the count in a word, with the loop bottom `movzx eax, word [esi] / test ax,ax / jne`; the build uses edi as a zero register and re-tests the word twice
void __fastcall PogoPrepWriteLinearFlowInlinees(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    unsigned short *ids = ds->inlinees;
    if (!ids || !*ids)
        return;
    void *mod = *(void **)((char *)node->field_4 + 8);
    void *name = *(void **)((char *)mod + 0x2f0);
    unsigned id = PogoDbLookupId(*(void **)name, 0xfffff, (unsigned)node->field_4);
    PogoDbWriteLinearFlowInlineesStart(id, *(unsigned short *)((char *)ids + 8));
    for (unsigned short *p = ids; *p; p++) {
        PogoDbWriteLinearFlowInlinee(*p);
        if (!*(unsigned short *)((char *)p + 2))
            break;
    }
    PogoDbWriteLinearFlowInlineesEnd();
}

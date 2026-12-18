// Looking up and reading a flow graph for a symbol.
extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetLastFG();
    __declspec(dllimport) void __stdcall PogoDbSetLastFG(void *fg);
    __declspec(dllimport) void *__stdcall PogoDbReadFlowGraphInfo();
}

struct tagPGDFUNCRECORD;
struct tagPGDFLOWGRAPHINFO;
struct tagFLOWGRAPH;

#pragma pack(push, 1)
struct PGDInfo {
    char field_0[0x50];
    void *funcRecord;
    void *lastFG;
};

struct tagSYMBOL {
    char field_0[0x58];
    PGDInfo *pgd;
};
#pragma pack(pop)

int __fastcall PogoPrepReadFG(void *fg, tagFLOWGRAPH **out);

// @ 0x10218f70 open regalloc: the original loads the imports into ebx/esi-cached pointers through the symbol's pgd at +0x9e; the build dereferences a local copy and keeps the lastFG pointer in esi, changing the register and address math
int __fastcall PogoPrepLookupFG(tagSYMBOL *sym, tagFLOWGRAPH **fgOut,
                               tagPGDFUNCRECORD **recOut, tagPGDFLOWGRAPHINFO **infoOut)
{
    PGDInfo *pgd = sym->pgd;
    if (!pgd->lastFG)
        return 0;
    void *last = PogoDbGetLastFG();
    PogoDbSetLastFG(pgd->funcRecord);
    *fgOut = (tagFLOWGRAPH *)pgd->lastFG;
    PogoPrepReadFG(pgd->lastFG, (tagFLOWGRAPH **)&pgd->lastFG);
    *recOut = (tagPGDFUNCRECORD *)pgd->lastFG;
    *infoOut = (tagPGDFLOWGRAPHINFO *)PogoDbReadFlowGraphInfo();
    PogoDbSetLastFG(last);
    return 1;
}

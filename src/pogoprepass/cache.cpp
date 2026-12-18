// Caching the last flow graph on a symbol's data set.
extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetLastFG();
}

struct tagPGDFUNCRECORD;

struct tagPGDDATA {
    char field_0[0x50];
    tagPGDFUNCRECORD *funcRecord;
    void *lastFG;
};

#pragma pack(push, 1)
struct PGDInfo {
    char field_0[0x9e];
    tagPGDDATA *data;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x58];
    PGDInfo *pgd;
};
#pragma pack(pop)

// @ 0x10218260 open regalloc: the original's symbol lives in esi and its record in edi with no third callee-saved register; the build takes ebx, esi and edi and re-reads the pointer for the second store
void __fastcall PogoPrepCacheFG(tagSYMBOL *sym, tagPGDFUNCRECORD *rec)
{
    PGDInfo *pgd = sym->pgd;
    void *fg = PogoDbGetLastFG();
    pgd->data->lastFG = fg;
    sym->pgd->data->funcRecord = rec;
}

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

// @ 0x10218260 exact
void __fastcall PogoPrepCacheFG(tagSYMBOL *sym, tagPGDFUNCRECORD *rec)
{
    // Copying rec into a local before the call keeps it in a callee-saved
    // register (edi) across PogoDbGetLastFG, as the original does.
    tagPGDFUNCRECORD *record = rec;
    PGDInfo *pgd = sym->pgd;
    pgd->data->lastFG = PogoDbGetLastFG();
    pgd->data->funcRecord = record;
}

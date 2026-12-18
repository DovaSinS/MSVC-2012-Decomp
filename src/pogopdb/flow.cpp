class ValidateNoWorkerWrite {};
template <typename T, typename V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern "C" __declspec(dllimport) int * __stdcall PogoDbGetLogicalModule();
extern "C" __declspec(dllimport) unsigned int __stdcall PogoDbLookupId(unsigned a, unsigned b, int c);

struct ProgInfo { char field_0[0x14]; unsigned int field_14; };
struct tagPROBEINFO {
    ProgInfo *field_0;
    char field_4[0xc];
    unsigned int field_10;
};
struct Module2 { char field_0[0x2f0]; int *field_2f0; };
struct tagSYMBOL { char field_0[4]; unsigned int field_4; Module2 *field_8; };
struct FlowRecord { char field_0[4]; unsigned int field_4; unsigned short words[1]; };
extern "C" __declspec(dllimport) FlowRecord * __stdcall PogoDbReadLinearFlowInlinees(unsigned id);

// @ 0x102172b0 open schedule: the original keeps the word scan's zero test at the top and duplicates the compare, while every source form here makes the compiler rotate the loop
int __fastcall PogoQueryLinearFlowInlinee(tagSYMBOL *sym, tagPROBEINFO *pi)
{
    ProgInfo *pinfo = pi->field_0;
    unsigned int symId = sym->field_4;
    int *pmodule;
    if (Ltcg.value) {
        pmodule = sym->field_8->field_2f0;
        if (!pmodule)
            return 0;
    } else {
        pmodule = PogoDbGetLogicalModule();
    }
    unsigned int id = PogoDbLookupId(symId, 0xfffff, *pmodule);
    if (!id)
        return 0;
    unsigned int target = pi->field_10;
    FlowRecord *rec = PogoDbReadLinearFlowInlinees(id);
    while (rec) {
        if (rec->field_4 == pinfo->field_14) {
            for (unsigned short *p = rec->words; *p; ++p) {
                if (*p == target)
                    return 1;
            }
        }
        rec = PogoDbReadLinearFlowInlinees(0);
    }
    return 0;
}

// Static live-instruction analysis of a call-graph node and its data set.
struct tagPOGODATASET {
    char field_0[0x30];
    int field_30;
};

struct PGDInfo {
    char field_0[0x10];
    tagPOGODATASET *ds;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    PGDInfo *pgd;
    char pad[0x39];
    int field_db;
};
#pragma pack(pop)

void __fastcall PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);

// @ 0x10218600 exact
void __fastcall PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *node)
{
    PogoPrepComputeStaticLiveInstDS(node, node->pgd->ds);
    node->field_db = node->pgd->ds->field_30;
}

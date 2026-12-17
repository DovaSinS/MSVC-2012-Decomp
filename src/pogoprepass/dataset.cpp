// Locating a call-graph node's data set by its id.
struct tagPOGODATASET {
    tagPOGODATASET *next;
    int field_4;
    unsigned long id;
};

struct tagPOGODATASETLIST {
    int field_0;
    int field_4;
    tagPOGODATASET *first;
};

// The pointer sits at an unaligned offset in this node.
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPOGODATASETLIST *datasets;
};
#pragma pack(pop)

// @ 0x10218f50 exact
tagPOGODATASET *__fastcall PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long id)
{
    for (tagPOGODATASET *ds = node->datasets->first; ds; ds = ds->next) {
        if (ds->id == id)
            return ds;
    }
    return 0;
}

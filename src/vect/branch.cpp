// Does a branch span the statement being vectorised?
#include "vect.h"

struct SpanBlock {
    SpanBlock *field_0;
    char pad[0xb4];
    void *field_b8;
};

struct SpanLoop {
    char pad[0x28];
    tagBLOCK *field_28;
};

struct SpanCond {
    char pad[0x2c];
    SpanLoop *field_2c;
};

// @ 0x101a4020 forced 0,2,5,6,3,4,8,9,10,7,1
bool __fastcall VECT_BranchSpansStmt(tagBLOCK *branch, tagBLOCK *stmt, Tuple *t)
{
    void *id = ((SpanBlock *)branch)->field_b8;
    if (id == ((SpanBlock *)stmt)->field_b8)
        return true;
    tagBLOCK *stop = ((SpanCond *)t->field_3c)->field_2c->field_28;
    SpanBlock *p = ((SpanBlock *)stmt)->field_0;
    while ((tagBLOCK *)p != stop) {
        if (p->field_b8 == id)
            return true;
        p = p->field_0;
    }
    return false;
}

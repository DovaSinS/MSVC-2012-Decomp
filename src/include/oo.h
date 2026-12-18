// Nodes of the optimisation/object graph (oograph.obj).
#pragma once

struct tagOONODE {
    int field_0;
    int field_4;
    tagOONODE *field_8;
};

struct tagOOHASH;

tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);

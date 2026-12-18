#include "tuple.h"

struct DtorMapSorter {
    bool operator()(Tuple *a, Tuple *b) const;
};

// @ 0x10166ff0 exact
bool DtorMapSorter::operator()(Tuple *a, Tuple *b) const
{
    return (unsigned short)a->field_24 < (unsigned short)b->field_24;
}

// Referencing the comparator keeps it in the object with function-level linking.
static bool DtorMapSorter_use(Tuple *a, Tuple *b)
{
    DtorMapSorter s;
    return s(a, b);
}

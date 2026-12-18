struct Region {
    int field_0;
    int kind;
};
struct StateEntry {
    int field_0;
    Region *region;
};
struct tagSTATETABLE {
    int count;
    StateEntry *entries;
};

// How many states of the table belong to a try block (kind 3).
// @ 0x1019dd80 forced 0,1,2,3,5,6,7,4
unsigned RgnMdCountTries(tagSTATETABLE *table)
{
    unsigned tries = 0;
    for (int i = 0; i < table->count; i++)
        if (table->entries[i].region && table->entries[i].region->kind == 3)
            tries++;
    return tries;
}

#include "tuple.h"
struct FaultInfo {
    char field_0[0x1c];
    Tuple *start;
    char field_20[0x14];
    tagFUNC *function;
    char field_38[0xc];
};
struct TryInfo {
    char field_0[0x38];
    Tuple *fault;
};
struct ExceptData {
    unsigned field_0;
    FaultInfo *info;
    char field_8[8];
    TryInfo *owner;
    char field_14[8];
};
extern TupleType g_103fa150;
char *getmem(unsigned, unsigned);

// @ 0x10182fc0 exact
Tuple *WvmEhMakeFault(tagFUNC *func, Tuple *start)
{
    Tuple *fault = Tuple::MakeExcept(0x58a, g_103fa150);
    ExceptData *&data = (ExceptData *&)fault->field_3c;
    ExceptData *record = (ExceptData *)getmem(8, sizeof(ExceptData));
    data = record;
    record->info = (FaultInfo *)getmem(8, sizeof(FaultInfo));
    data->info->function = func;
    data->info->start = start;
    ((ExceptData *)start->field_3c)->owner->fault = fault;
    fault->field_2c = start->field_2c;
    return fault;
}

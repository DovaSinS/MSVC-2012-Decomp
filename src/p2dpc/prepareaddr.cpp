#include "p2dpc.h"

struct tagFUNC;
struct SymWalkData {
    unsigned char type;
    int pad[9];
    int field_3c;
};
struct FuncList {
    FuncList *next;
    int count;
    int pad[1];
    SymWalkData *items;
};

extern __declspec(thread) FuncList *tls_11534;
void *__fastcall sub_102342d0();
void __fastcall SymWalkFunction(tagFUNC *, void (__fastcall *)(tagSYMWALKDATA *), int);
void __fastcall sub_10235590(tagSYMWALKDATA *);
Tuple **__fastcall AllocateArray(int, unsigned);

struct PointsToAnalysis {
    tagFUNC *func;
    int generation;
    Tuple **tuples;
private:
    void __thiscall PrepareForAddrOfAnalysis();
};

// @ 0x10235510 open schedule: original keeps this in edi and uses fs:[0x2c] TLS access inline; this build uses different registers.
void __thiscall PointsToAnalysis::PrepareForAddrOfAnalysis()
{
    *(int *)((char *)sub_102342d0() + 0x44) = 1;
    SymWalkFunction(func, sub_10235590, 0);
    generation = *(int *)((char *)sub_102342d0() + 0x44) - 1;
    tuples = AllocateArray(7, generation);
    FuncList *list = tls_11534;
    for (FuncList *fl = list; fl; fl = fl->next) {
        for (SymWalkData *d = fl->items; (char *)d < (char *)fl->items + fl->count; d = (SymWalkData *)((char *)d + 0x64)) {
            if (d->type != 0x10 && d->field_3c)
                tuples[d->field_3c - 1] = (Tuple *)d;
        }
    }
}

class TupleType;
struct tagSYM {
    int pad[0x38 / 4];
    int field_38;
    int pad2[(0x50 - 0x3c) / 4];
    unsigned char field_50;
};
struct ptrInfo {
    unsigned first;
    unsigned second;
};
extern "C" void *__cdecl operator new(unsigned, void *);
template <class K, class V> struct Tree {
    void __fastcall insert(void *);
};
void __fastcall sub_102342d0();

struct PointsToAnalysis {
    int pad[0xc];
    Tree<unsigned, ptrInfo> *tags;
private:
    void __thiscall AssignTagToSym(tagSYM *);
};

// @ 0x1022c160 open regalloc: original keeps this in edx and uses a memory copy for the map value; this build uses different registers.
void __thiscall PointsToAnalysis::AssignTagToSym(tagSYM *sym)
{
    int gen = ++*(int *)((char *)this + 0x10);
    sym->field_50 |= 8;
    sym->field_38 = gen;

    struct Pair { unsigned key; ptrInfo value; } pair;
    pair.key = 9;
    pair.value.first = gen;
    pair.value.second = gen;
    tags->insert(&pair);
}

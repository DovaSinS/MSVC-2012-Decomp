// build: /O2
// Pool allocations of DPC helper objects.
#include <new>

char *__fastcall getmem(unsigned pool, unsigned size);

struct D3DCompilerHandle { char field_0[16]; };
struct IntrinsicsIncludeHandler { void *vptr; char pad[8]; };
struct HLSLCodeSegLoc { int field_0[5]; };

struct GroupSharedSymMap {
    void *field_0;
    GroupSharedSymMap();
};
struct Tuple;
struct TupleToHLSLCodeSegLocMap {
    int field_0[5];
    TupleToHLSLCodeSegLocMap(Tuple *);
};

GroupSharedSymMap::GroupSharedSymMap() : field_0(0) {}

// @ 0x102268d0 open frame: the original calls a nested map allocator while this build only zeroes the field
GroupSharedSymMap *__cdecl sub_102268d0()
{
    GroupSharedSymMap *p = (GroupSharedSymMap *)getmem(0, 4);
    if (p) { p->field_0 = 0; }
    return p ? p : 0;
}

// @ 0x10226920 open other: the original uses an overflow-checking multiply (or 0x80000000 into the size), this build just shifts n
unsigned short *__cdecl sub_10226920(unsigned n)
{
    return (unsigned short *)getmem(8, n * 2);
}

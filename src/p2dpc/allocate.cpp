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

// @ 0x10226760 open other: the original inlines the constant pool/size into registers and writes back the zero for its readback, this build uses a stack frame
D3DCompilerHandle *__cdecl sub_10226760()
{
    D3DCompilerHandle *p = (D3DCompilerHandle *)getmem(5, 16);
    if (p) {
        *(int *)((char *)p + 12) = 0;
        volatile int readback = *(int *)((char *)p + 12);
        (void)readback;
    }
    return p ? p : 0;
}

// @ 0x102267a0 open other: the original stores the handler's vftable pointer, this build writes zero and uses a different push/pop order for the pool and size
IntrinsicsIncludeHandler *__cdecl sub_102267a0()
{
    IntrinsicsIncludeHandler *p = (IntrinsicsIncludeHandler *)getmem(8, 12);
    if (p) p->vptr = 0;
    return p ? p : 0;
}

// @ 0x102267c0 open other: the original copies the 20-byte record with rep movsd, this build copies each field separately
HLSLCodeSegLoc *__cdecl sub_102267c0(HLSLCodeSegLoc const &src)
{
    HLSLCodeSegLoc *p = (HLSLCodeSegLoc *)getmem(0, 20);
    if (p) { *p = src; return p; }
    return 0;
}

// @ 0x102268d0 open frame: the original calls a nested map allocator while this build only zeroes the field
GroupSharedSymMap *__cdecl sub_102268d0()
{
    GroupSharedSymMap *p = (GroupSharedSymMap *)getmem(0, 4);
    if (p) { p->field_0 = 0; }
    return p ? p : 0;
}

// @ 0x10226900 open frame: the original constructs the map in place with no exception handler, this build sets up an SEH frame and calls the constructor
TupleToHLSLCodeSegLocMap *__cdecl sub_10226900(Tuple *t)
{
    TupleToHLSLCodeSegLocMap *p = (TupleToHLSLCodeSegLocMap *)getmem(0, 20);
    if (p) { new (p) TupleToHLSLCodeSegLocMap(t); return p; }
    return 0;
}

// @ 0x10226920 open other: the original uses an overflow-checking multiply (or 0x80000000 into the size), this build just shifts n
unsigned short *__cdecl sub_10226920(unsigned n)
{
    return (unsigned short *)getmem(8, n * 2);
}

// @ 0x102269c0 open other: the original uses an overflow-checking multiply (or 0x80000000 into the size), this build just shifts n
unsigned short *__cdecl sub_102269c0(unsigned n)
{
    return (unsigned short *)getmem(0, n * 2);
}

// @ 0x102269e0 open other: the original uses an overflow-checking multiply (or 0x80000000 into the size), this build just scales n
unsigned int *__cdecl sub_102269e0(unsigned n)
{
    return (unsigned int *)getmem(0, n * 4);
}

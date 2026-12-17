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
#include "pool.h"

struct callStubInfo {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
    int pad34;
    int f38, f3c, f40, f44, f48, f4c, f50, f54, f58;
    int f5c;
    int f60;
    int pad64, pad68, pad6c, pad70;
    int f74, f78, f7c, f80, f84, f88, f8c;
};

template <int N, class T> T* __fastcall Allocate();

// @ 0x102267e0 exact
template <> callStubInfo* __fastcall Allocate<0, callStubInfo>()
{
    callStubInfo *p = (callStubInfo *)getmem(0, sizeof(callStubInfo));
    if (p) {
        p->f4 = 0;
        p->f0 = 0;
        p->f8 = 0; p->fc = 0; p->f10 = 0; p->f14 = 0;
        p->f18 = 0; p->f1c = 0; p->f20 = 0; p->f24 = 0;
        p->f28 = 0; p->f2c = 0; p->f30 = 0;
        p->f38 = 0; p->f3c = 0; p->f40 = 0; p->f44 = 0;
        p->f48 = 0; p->f4c = 0; p->f50 = 0; p->f54 = 0;
        p->f58 = 0; p->f5c = 1; p->f60 = 0;
        p->f74 = 0; p->f78 = 0; p->f7c = 0; p->f80 = 0;
        p->f84 = 0; p->f88 = 0; p->f8c = 0;
        return p;
    }
    return 0;
}

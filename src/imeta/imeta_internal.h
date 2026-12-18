// Internal interface declarations for the decompiled imeta.obj functions.
#pragma once
#include "fleet/tuple_s035.h"
#include "pool.h"

struct tagCILMETASCOPE;
struct tagCORSIG;
struct tagCORSIGBUILDER;

typedef void (__stdcall *MDMethod0)();

// The vtable of the metadata import interface. Slots are counted in dwords.
// Unused slots are declared as plain virtual functions so that the ones we
// call land at their original offsets.
struct IMDInternalImport {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(0)  VS(1)  VS(2)  VS(3)  VS(4)  VS(5)  VS(6)  VS(7)
    VS(8)  VS(9)  VS(10) VS(11)
    virtual int __stdcall GetTypeDefProps(unsigned token, wchar_t *name, unsigned long capacity,
        unsigned long *length, unsigned long *flags, unsigned *extends) = 0;
    VS(13) VS(14) VS(15) VS(16) VS(17) VS(18) VS(19)
    VS(20) VS(21) VS(22) VS(23) VS(24) VS(25) VS(26) VS(27) VS(28) VS(29)
    // slot 30 (0x78): get method properties
    virtual int __stdcall GetMethodProps(unsigned token, unsigned *owner, wchar_t *name, unsigned long capacity,
        unsigned long *length, unsigned long *flags, const unsigned char **signature,
        unsigned long *size, unsigned long *rva, unsigned long *implFlags) = 0;
    VS(31) VS(32) VS(33) VS(34) VS(35) VS(36) VS(37) VS(38)
    // slot 39 (0x9c): get field RVA
    virtual int __stdcall GetRVA(unsigned token, unsigned long *rva, unsigned long *implFlags) = 0;
    VS(40)
    // slot 41 (0xa4): get signature from token
    virtual void __stdcall GetSigFromToken(unsigned long, const unsigned char **, unsigned long *) = 0;
    // slot 42 (0xa8): get module ref name (called twice with a size out param)
    virtual int __stdcall md_0xa8(unsigned long token, unsigned short *name, unsigned long cch, unsigned long *needed) = 0;
    VS(43) VS(44) VS(45) VS(46) VS(47) VS(48) VS(49) VS(50) VS(51) VS(52)
    VS(53) VS(54)
    // slot 55 (0xdc): find type ref in a scope
    virtual int __stdcall md_0xdc(unsigned long *, const unsigned short *, unsigned short, unsigned long) = 0;
    // slot 56 (0xe0): get member def flags
    virtual int __stdcall md_0xe0(unsigned long token, unsigned long *flags, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long) = 0;
    // slot 57 (0xe4): get field RVA by token
    virtual int __stdcall md_0xe4(unsigned long token, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long) = 0;
#undef VS
};

struct MetadataEmit {
    struct Methods {
        MDMethod0 field_0[48];
        int (__stdcall *SetMethodImplFlags)(MetadataEmit *, unsigned, unsigned long);
    } *methods;
};

struct tagCILMETASCOPE {
    unsigned char field_0[0x18];
    IMDInternalImport *p18;
    MetadataEmit *p1c;
    char field_20[0x18];
};

// Find a type by name from the second scope, then by that name in the first.
// build: /GS
struct tagCILMETASCOPE;

// The import at scope+0x18: slot 12 reads a type reference's name, slot 9
// looks a name up, and slot 55 is the fallback lookup.
struct FindImport {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual int __stdcall FindByNameStub(unsigned short *name, unsigned zero, unsigned *result) = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual int __stdcall TypeRefPropsStub(unsigned arg, unsigned short *name, unsigned size,
        unsigned a, unsigned b, unsigned c) = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual int __stdcall FindTypeRefStub(unsigned zero, unsigned short *name, unsigned *result) = 0;
};

struct FindScope {
    unsigned char field_0[0x18];
    FindImport *p18;
};

// @ 0x101efb80 exact
unsigned __fastcall IMetaFindTypeFromScope(tagCILMETASCOPE *scope, tagCILMETASCOPE *scope2, unsigned arg)
{
    unsigned short buffer[0x1020];
    unsigned result;
    ((FindScope *)scope2)->p18->TypeRefPropsStub(arg, buffer, 0x1020, 0, 0, 0);
    int r = ((FindScope *)scope)->p18->FindByNameStub(buffer, 0, &result);
    if (r < 0) {
        r = ((FindScope *)scope)->p18->FindTypeRefStub(0, buffer, &result);
        if (r < 0)
            return 0;
    }
    return result;
}

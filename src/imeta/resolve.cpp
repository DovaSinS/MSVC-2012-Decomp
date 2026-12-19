// Resolve a type reference by name through the first scope, then look it up by that name in the second.
// build: /GS
struct tagCILMETASCOPE;

// The import at scope+0x18: slot 14 reads a type reference's name and
// out length, and slot 9 looks a name up again for a token.
struct ResolveImport {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual int __stdcall ResolveStub(unsigned short *name, unsigned zero, unsigned *result) = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual int __stdcall TypeRefPropsStub(unsigned token, unsigned zero,
        unsigned short *name, unsigned size, unsigned *out) = 0;
};

struct ResolveScope {
    unsigned char field_0[0x18];
    ResolveImport *p18;
};

// @ 0x101f1bb0 exact
unsigned __fastcall IMetaResolveTypeRef(tagCILMETASCOPE *scope, unsigned token, tagCILMETASCOPE *scope2)
{
    unsigned short name[0x3e8];
    unsigned result = 0;
    unsigned len;
    ((ResolveScope *)scope)->p18->TypeRefPropsStub(token, 0, name, 0x3e8, &len);
    int r = ((ResolveScope *)scope2)->p18->ResolveStub(name, 0, &result);
    if (r >= 0)
        return result;
    return 0;
}

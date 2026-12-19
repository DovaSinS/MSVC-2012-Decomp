struct IMetaDataImport {
    virtual long __stdcall f0() = 0;
    virtual long __stdcall f1() = 0;
    virtual long __stdcall f2() = 0;
    virtual long __stdcall f3() = 0;
    virtual long __stdcall f4() = 0;
    virtual long __stdcall f5() = 0;
    virtual long __stdcall f6() = 0;
    virtual long __stdcall f7() = 0;
    virtual long __stdcall f8() = 0;
    virtual long __stdcall f9() = 0;
    virtual long __stdcall f10() = 0;
    virtual long __stdcall f11() = 0;
    virtual long __stdcall f12() = 0;
    virtual long __stdcall f13() = 0;
    virtual long __stdcall f14() = 0;
    virtual long __stdcall f15() = 0;
    virtual long __stdcall f16() = 0;
    virtual long __stdcall f17() = 0;
    virtual long __stdcall f18() = 0;
    virtual long __stdcall f19() = 0;
    virtual long __stdcall f20() = 0;
    virtual long __stdcall f21() = 0;
    virtual long __stdcall f22() = 0;
    virtual long __stdcall f23() = 0;
    virtual long __stdcall f24() = 0;
    virtual long __stdcall f25() = 0;
    virtual long __stdcall f26() = 0;
    virtual long __stdcall f27() = 0;
    virtual long __stdcall f28() = 0;
    virtual long __stdcall f29() = 0;
    virtual long __stdcall f30() = 0;
    virtual long __stdcall f31() = 0;
    virtual long __stdcall f32() = 0;
    virtual long __stdcall f33() = 0;
    virtual long __stdcall f34() = 0;
    virtual long __stdcall f35() = 0;
    virtual long __stdcall f36() = 0;
    virtual long __stdcall f37() = 0;
    virtual long __stdcall f38() = 0;
    virtual long __stdcall f39() = 0;
    virtual long __stdcall f40() = 0;
    virtual long __stdcall f41() = 0;
    virtual long __stdcall f42() = 0;
    virtual long __stdcall f43() = 0;
    virtual long __stdcall f44() = 0;
    virtual long __stdcall f45() = 0;
    virtual long __stdcall f46() = 0;
    virtual long __stdcall f47() = 0;
    virtual long __stdcall f48() = 0;
    virtual long __stdcall f49() = 0;
    virtual long __stdcall f50() = 0;
    virtual long __stdcall f51() = 0;
    virtual long __stdcall f52() = 0;
    virtual long __stdcall f53() = 0;
    virtual long __stdcall f54() = 0;
    virtual long __stdcall f55() = 0;
    virtual long __stdcall f56() = 0;
    virtual long __stdcall GetFieldProps(unsigned field, unsigned *type, unsigned short *name, unsigned long size, unsigned long *length,
                                         unsigned long *attributes, const void **signature, unsigned long *signatureSize,
                                         unsigned long *valueType, const void **value, unsigned long *valueSize) = 0;
};
struct tagCILMETASCOPE {
    char field_0[0x18];
    IMetaDataImport *import;
};

// 1 for a static field (fdStatic), and for anything that is not a field definition.
// @ 0x1013c3c0 forced 0,2,3,1
int IMetaIsStaticField(tagCILMETASCOPE *scope, unsigned field)
{
    if ((field & 0xff000000) != 0x4000000)
        return 1;
    unsigned long attributes;
    scope->import->GetFieldProps(field, 0, 0, 0, 0, &attributes, 0, 0, 0, 0, 0);
    return attributes & 0x10;
}

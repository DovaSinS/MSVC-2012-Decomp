// COM methods that allocate a CLinkData object and hand it out through a COM interface.
struct ILinkDataRO { virtual void f(); };
extern const void *GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
long __fastcall ExternalQueryInterface(void *, const void *, ILinkDataRO **);
void __fastcall AllocBuffer(void *, int);
void __fastcall LtcgGetCOFFFileName(void *, void *);

extern char g_1003d710[];       // ??_7XLinkDataRO@CLinkData@@6B@
extern char g_1003d724[];       // ??_7XLinkDataRW@CLinkData@@6B@

struct CLinkData {
    int field_0, field_4, field_8, field_c, field_10;
    void *vt_ro, *vt_rw;
    static void *__fastcall operator new(unsigned int);
};

namespace CObjectContrib {
struct XObjectContrib {
    virtual long __stdcall RgLineNo(ILinkDataRO **);
};
}

namespace CCOFFSym {
struct XCOFFSymRW {
    virtual long __stdcall SzFile(ILinkDataRO **);
};
}

// @ 0x10224aa0 open schedule: compiler hoists the out pointer into edi and materialises the vtable addresses into eax; original uses direct relocations
long __stdcall CObjectContrib::XObjectContrib::RgLineNo(ILinkDataRO **out)
{
    CLinkData *d = (CLinkData *)CLinkData::operator new(0x1c);
    if (d) {
        d->vt_ro = g_1003d710;
        d->vt_rw = g_1003d724;
        d->field_10 = 0; d->field_0 = 0; d->field_8 = 0; d->field_c = 0;
    }
    if (!d)
        return 0x8007000e;
    long rc = ExternalQueryInterface(d, &GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, out);
    if (rc < 0)
        return rc;
    d->field_c = 1;
    AllocBuffer(d, 0);
    *out = (ILinkDataRO *)d;
    return 0;
}

// @ 0x10224c20 open schedule: same allocation prologue mismatch as RgLineNo
long __stdcall CCOFFSym::XCOFFSymRW::SzFile(ILinkDataRO **out)
{
    CLinkData *d = (CLinkData *)CLinkData::operator new(0x1c);
    if (d) {
        d->vt_ro = g_1003d710;
        d->vt_rw = g_1003d724;
        d->field_10 = 0; d->field_0 = 0; d->field_8 = 0; d->field_c = 0;
    }
    if (!d)
        return 0x8007000e;
    long rc = ExternalQueryInterface(d, &GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, out);
    if (rc < 0)
        return rc;
    d->field_c = 1;
    LtcgGetCOFFFileName((void *)((char *)-0x18), d);
    unsigned long long err = (unsigned long long)(-(long)rc);
    return (long)(0x80004005 + (err ? 0 : 0));
}

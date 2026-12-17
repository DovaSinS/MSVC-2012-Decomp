// COM object wrappers and the LTCG helpers behind them.
struct ILinkDataRO { virtual void f(); };
unsigned long long __fastcall LtcgObjtkFromSzSymbol(char *);

namespace CC2 {
struct XCOFFObj {
    virtual long __stdcall ObjtkFromSzSymbol(ILinkDataRO *, unsigned long long *);
};
}

// @ 0x10224830 exact
long __stdcall CC2::XCOFFObj::ObjtkFromSzSymbol(ILinkDataRO *obj, unsigned long long *tok)
{
    void *local;
    void **vt = *(void ***)obj;
    long rc = ((long (__stdcall *)(void *, void **, void *))vt[3])(obj, (void **)&obj, &local);
    if (rc < 0)
        return 0x80004005;
    unsigned long long t = LtcgObjtkFromSzSymbol((char *)obj);
    *tok = t;
    if (t == ~0ULL)
        return 0x80004005;
    return 0;
}

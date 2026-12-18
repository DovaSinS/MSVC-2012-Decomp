// The COM wrapper objects around the compiler's object-file readers (utccom.obj).
// Each wrapper sits at a fixed offset inside its owner; the forwarding methods
// subtract that offset before calling the owner's helper.
struct _GUID;
struct IEnumExternalFilenames;

#define OWNER(name) struct name { int ExternalQueryInterface(const _GUID *, void **); unsigned ExternalRelease();

struct CC2 {
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned ExternalRelease();

    struct XCOFFObj {
        virtual long __stdcall Close(int);
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual long __stdcall Skip(unsigned long);
    };
    struct XEnumPublics {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual long __stdcall Skip(unsigned long);
    };
    struct XCOFFSymTabRO { virtual unsigned long __stdcall AddRef(); };
    struct XCOFFSymTabRW { virtual unsigned long __stdcall AddRef(); };
};

struct CCOFFAuxSym {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XCOFFAuxSym { virtual long __stdcall QueryInterface(const _GUID &, void **); };
};

struct CCOFF {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XEnumCOFFSymRO { virtual long __stdcall QueryInterface(const _GUID &, void **); };
    struct XEnumCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
    };
    struct XEnumContrib { virtual long __stdcall QueryInterface(const _GUID &, void **); };
};

struct CCOFFSym {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XCOFFSymRO { virtual long __stdcall QueryInterface(const _GUID &, void **); };
    struct XEnumAuxSym { virtual long __stdcall QueryInterface(const _GUID &, void **); };
    struct XCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall FCOMSymbol(int *);
    };
};

struct CLinkData {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XLinkDataRO { virtual long __stdcall QueryInterface(const _GUID &, void **); };
    struct XLinkDataRW { virtual long __stdcall QueryInterface(const _GUID &, void **); };
};

struct CLinkError {
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned ExternalRelease();
    struct XLinkError2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall DwInfo(unsigned long *);
        virtual long __stdcall Objtk1(unsigned long long *);
        virtual long __stdcall Objtk2(unsigned long long *);
    };
};

struct CObjectContrib {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XObjectContrib {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall ISection(unsigned long *);
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
    };
};

struct CPublicSym {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XPublicSym { virtual long __stdcall QueryInterface(const _GUID &, void **); };
};

struct CEnumExternalFilenames {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XEnumExternalFilenames {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall Reset();
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Next(unsigned long, char **, const char **);
        virtual long __stdcall Clone(IEnumExternalFilenames **);
    };
    struct XEnumExternalFilenames2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall Reset();
    };
};

// ---- constructors ----------------------------------------------------------

// @ 0x10224180 exact
template <class T> struct InterlockedMax { volatile T value; InterlockedMax(); };
template <class T> InterlockedMax<T>::InterlockedMax() { value = 0; }
template struct InterlockedMax<unsigned long>;

// ---- COFF object: methods --------------------------------------------------

// @ 0x102242c0 exact
long __stdcall CC2::XCOFFObj::Close(int) { return 0x80004001; }

// @ 0x102248a0 exact
long __stdcall CC2::XCOFFObj::QueryInterface(const _GUID &r, void **p)
{
    return ((CC2 *)((char *)this - 0x1c))->ExternalQueryInterface(&r, p);
}

// @ 0x10224880 exact
long __stdcall CCOFFAuxSym::XCOFFAuxSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFAuxSym *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x102248c0 exact
long __stdcall CCOFFSym::XCOFFSymRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFSym *)((char *)this - 0x14))->ExternalQueryInterface(&r, p);
}

// @ 0x102248e0 exact
long __stdcall CCOFFSym::XEnumAuxSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFSym *)((char *)this - 0x10))->ExternalQueryInterface(&r, p);
}

// @ 0x10224900 exact
long __stdcall CCOFF::XEnumCOFFSymRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x10224920 exact
long __stdcall CCOFF::XEnumCOFFSymRW::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 0xc))->ExternalQueryInterface(&r, p);
}

// @ 0x10224940 exact
long __stdcall CCOFF::XEnumContrib::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 4))->ExternalQueryInterface(&r, p);
}

// @ 0x10224960 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::QueryInterface(const _GUID &r, void **p)
{
    return ((CEnumExternalFilenames *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x10224980 exact
long __stdcall CC2::XEnumPublics::QueryInterface(const _GUID &r, void **p)
{
    return ((CC2 *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x102249a0 exact
long __stdcall CLinkData::XLinkDataRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkData *)((char *)this - 0x14))->ExternalQueryInterface(&r, p);
}

// @ 0x102249c0 exact
long __stdcall CLinkData::XLinkDataRW::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkData *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x102249e0 exact
long __stdcall CLinkError::XLinkError2::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkError *)((char *)this - 0x28))->ExternalQueryInterface(&r, p);
}

// @ 0x10224a00 exact
long __stdcall CObjectContrib::XObjectContrib::QueryInterface(const _GUID &r, void **p)
{
    return ((CObjectContrib *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x10224a20 exact
long __stdcall CPublicSym::XPublicSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CPublicSym *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

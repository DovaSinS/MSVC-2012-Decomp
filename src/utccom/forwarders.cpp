// Vtable-forwarding methods of the COM wrappers (utccom.obj).
struct IEnumExternalFilenames;

struct CLinkError {
    static void __stdcall operator delete(void *);
    char pad[0x20];
    long volatile refcount;
    unsigned long ExternalRelease();
    struct XLinkError2 {
        virtual unsigned long __stdcall Release();
        virtual long __stdcall DwInfo(unsigned long *);
        virtual long __stdcall Objtk1(unsigned long long *);
        virtual long __stdcall Objtk2(unsigned long long *);
    };
};

struct CEnumExternalFilenames {
    void *inner;
    struct XEnumExternalFilenames {
        virtual long __stdcall Reset();
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Next(unsigned long, char **, const char **);
        virtual long __stdcall Clone(IEnumExternalFilenames **);
    };
    struct XEnumExternalFilenames2 {
        virtual long __stdcall Reset();
    };
};

// @ 0x10224a40 exact
unsigned long __stdcall CLinkError::XLinkError2::Release()
{
    CLinkError *owner = (CLinkError *)((char *)this - 0x28);
    return owner->ExternalRelease();
}

// @ 0x10224a60 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Reset()
{
    *(volatile long *)((char *)this - 0xc) = 0;
    return 0;
}

// @ 0x10224a80 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Reset()
{
    void **self = (void **)((char *)this + 4);
    void ***vt = (void ***)self;
    return ((long (__stdcall *)(void *))(*vt)[5])(self);
}

// @ 0x102242d0 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Clone(IEnumExternalFilenames **out)
{
    void **self = (void **)((char *)this + 4);
    void ***vt = (void ***)self;
    return ((long (__stdcall *)(void *, IEnumExternalFilenames **))(*vt)[6])(self, out);
}

// @ 0x10224bb0 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Skip(unsigned long n)
{
    void **self = (void **)((char *)this + 4);
    void ***vt = (void ***)self;
    return ((long (__stdcall *)(void *, unsigned long))(*vt)[4])(self, n);
}

// Accessors of XLinkError2 and XObjectContrib (utccom.obj).
// The COM wrappers sit inside their owners; the fields live before the wrapper.
struct ObjContribSection { char pad[8]; unsigned long field_8; };
struct ObjContribOwner { char pad[4]; ObjContribSection *section; };

struct CLinkError {
    struct XLinkError2 {
        virtual long __stdcall DwInfo(unsigned long *);
        virtual long __stdcall Objtk1(unsigned long long *);
        virtual long __stdcall Objtk2(unsigned long long *);
    };
};

struct CObjectContrib {
    struct XObjectContrib {
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
    };
};

// @ 0x102243e0 exact
long __stdcall CLinkError::XLinkError2::DwInfo(unsigned long *out)
{
    if (!*(long *)((char *)this - 8))
        return 0x80004005;
    *out = *(unsigned long *)((char *)this - 0xc);
    return 0;
}

// @ 0x102247d0 exact
long __stdcall CLinkError::XLinkError2::Objtk1(unsigned long long *out)
{
    if (!*(long *)((char *)this - 8))
        return 0x80004005;
    ((unsigned long *)out)[0] = *(unsigned long *)((char *)this - 0x20);
    ((unsigned long *)out)[1] = *(unsigned long *)((char *)this - 0x1c);
    return 0;
}

// @ 0x10224800 exact
long __stdcall CLinkError::XLinkError2::Objtk2(unsigned long long *out)
{
    if (!*(long *)((char *)this - 8))
        return 0x80004005;
    ((unsigned long *)out)[0] = *(unsigned long *)((char *)this - 0x18);
    ((unsigned long *)out)[1] = *(unsigned long *)((char *)this - 0x14);
    return 0;
}

// @ 0x102242a0 exact
long __stdcall CObjectContrib::XObjectContrib::Characteristics(unsigned long *out)
{
    ObjContribOwner *owner = *(ObjContribOwner **)((char *)this - 8);
    *out = owner->section->field_8;
    return 0;
}

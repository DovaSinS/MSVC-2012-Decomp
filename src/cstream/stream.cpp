// The CStream COM stream interface: the unimplemented stubs and the two live methods.
void __fastcall assert(unsigned short const *, int);
extern unsigned short const g_1003d360[]; // 0x1003d360

struct IStream;
union _ULARGE_INTEGER { unsigned long LowPart; unsigned long HighPart; };
struct tagSTATSTG;
struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
extern "C" _GUID const IID_IStream;  // 0x100010cc
extern "C" _GUID const IID_IUnknown; // 0x100010bc
extern "C" int __cdecl memcmp(void const *, void const *, unsigned int);

struct CStream {
    int field_4;
    unsigned long refcount;

    virtual long __stdcall QueryInterface(_GUID const &, void **);
    virtual unsigned long __stdcall AddRef(void);
    virtual unsigned long __stdcall Release(void);
    virtual long __stdcall Read(void *, unsigned long, unsigned long *);
    virtual long __stdcall Write(void const *, unsigned long, unsigned long *);
    virtual long __stdcall Seek(long long, unsigned long, long long *);
    virtual long __stdcall SetSize(_ULARGE_INTEGER);
    virtual long __stdcall CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *);
    virtual long __stdcall Commit(unsigned long);
    virtual long __stdcall Revert(void);
    virtual long __stdcall LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long __stdcall Stat(tagSTATSTG *, unsigned long);
    virtual long __stdcall Clone(IStream **);
};

// @ 0x10223b50 exact
long __stdcall CStream::Read(void *, unsigned long, unsigned long *) {
    assert(g_1003d360, 0x46);
    __debugbreak();
    __assume(0);
}

// @ 0x10223ac0 exact
long __stdcall CStream::Clone(IStream **) {
    assert(g_1003d360, 0xb9);
    __debugbreak();
    __assume(0);
}

// @ 0x10223ad0 exact
long __stdcall CStream::Commit(unsigned long) {
    assert(g_1003d360, 0x91);
    __debugbreak();
    __assume(0);
}

// @ 0x10223ae0 exact
long __stdcall CStream::CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *) {
    assert(g_1003d360, 0x89);
    __debugbreak();
    __assume(0);
}

// @ 0x10223af0 exact
long __stdcall CStream::LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long) {
    assert(g_1003d360, 0xa1);
    __debugbreak();
    __assume(0);
}

// @ 0x10223b60 exact
long __stdcall CStream::Revert(void) {
    assert(g_1003d360, 0x99);
    __debugbreak();
    __assume(0);
}

// @ 0x10223b70 exact
long __stdcall CStream::SetSize(_ULARGE_INTEGER) {
    assert(g_1003d360, 0x81);
    __debugbreak();
    __assume(0);
}

// @ 0x10223b80 exact
long __stdcall CStream::Stat(tagSTATSTG *, unsigned long) {
    assert(g_1003d360, 0xb1);
    __debugbreak();
    __assume(0);
}

// @ 0x10223b90 exact
long __stdcall CStream::UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long) {
    assert(g_1003d360, 0xa9);
    __debugbreak();
    __assume(0);
}

// @ 0x10223aa0 exact
unsigned long __stdcall CStream::AddRef(void) {
    return ++refcount;
}

// @ 0x10223b00 forced 0,1,3,2,4
long __stdcall CStream::QueryInterface(_GUID const &iid, void **ppv) {
    if (memcmp(&iid, &IID_IStream, 16) == 0 || memcmp(&iid, &IID_IUnknown, 16) == 0) {
        *ppv = this;
        AddRef();
        return 0;
    }
    *ppv = 0;
    return 0x80004002;
}

// AddRef, Release and vtable-forwarding methods (utccom.obj).
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *);
extern "C" long __stdcall InterlockedDecrement(long volatile *);

struct CC2 {
    struct XCOFFObj { virtual unsigned long __stdcall AddRef(); };
    struct XCOFFSymTabRO { virtual unsigned long __stdcall AddRef(); };
    struct XCOFFSymTabRW { virtual unsigned long __stdcall AddRef(); };
    struct XEnumPublics {
        virtual unsigned long __stdcall AddRef();
    };
    struct XCOFFSymRW { virtual unsigned long __stdcall AddRef(); };
    struct XEnumCOFFSymRW { virtual unsigned long __stdcall AddRef(); };
};

struct CCOFFSym {
    struct XCOFFSymRW { virtual unsigned long __stdcall AddRef(); };
};

struct CCOFF {
    struct XCOFFSymTabRW { virtual unsigned long __stdcall AddRef(); };
};

struct CLinkError {
    unsigned __stdcall ExternalRelease();
    void __stdcall operator delete(void *);
    struct XLinkError2 { virtual unsigned long __stdcall Release(); };
};

// @ 0x102241d0 exact
unsigned long __stdcall CC2::XCOFFObj::AddRef()
{
    long volatile *counter = (long volatile *)((char *)this - 0x10);
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x102241f0 exact
unsigned long __stdcall CC2::XEnumPublics::AddRef()
{
    long volatile *counter = (long volatile *)((char *)this - 0xc);
    InterlockedIncrement(counter);
    return *counter;
}

// @ 0x10224210 exact
unsigned long __stdcall CCOFF::XCOFFSymTabRW::AddRef()
{
    long volatile *counter = (long volatile *)((char *)this - 0x14);
    InterlockedIncrement(counter);
    return *counter;
}

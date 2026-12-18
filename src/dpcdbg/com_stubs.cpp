// build: /O2
// An unimplemented COM entry point, shared by several interfaces at the same address.
struct IUnknown;

namespace CC2 {
struct XObjHandler6 {
    virtual long __stdcall Init(IUnknown *, int, int, int, unsigned short **);
};
}

// @ 0x1023fb20 exact
long __stdcall CC2::XObjHandler6::Init(IUnknown *, int, int, int, unsigned short **)
{
    return 0x80004001;             // E_NOTIMPL
}

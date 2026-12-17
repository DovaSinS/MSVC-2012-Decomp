// FCOMSymbol (utccom.obj).
// The original calls the CRT's __SEH_prolog4 directly (varargs stdcall so the COFF name has
// no @N suffix) and then SEH_epilog4.  With a direct call the compiler always schedules
// `call SEH_epilog4` before `mov eax,0x80004001` because it sees no EAX dependency; a
// dllimport indirection restores the order but emits an indirect call and one extra byte.
extern "C" void __stdcall _SEH_prolog4(...);
extern "C" void SEH_epilog4(void);
extern void *g_102e0d78;

struct CCOFFSym { struct XCOFFSymRW {
    virtual long __stdcall FCOMSymbol(int *);
}; };

// @ 0x10224520 open other: call to SEH_epilog4 is scheduled before mov eax; a direct
// call cannot be forced after it in C++ (no EAX input to the callee)
long __stdcall CCOFFSym::XCOFFSymRW::FCOMSymbol(int *)
{
    ((void (__stdcall *)(void *, unsigned long))_SEH_prolog4)(&g_102e0d78, 8);
    long r = 0x80004001;
    SEH_epilog4();
    return r;
}
// The SEH wrappers now live in seh_wrappers.cpp.

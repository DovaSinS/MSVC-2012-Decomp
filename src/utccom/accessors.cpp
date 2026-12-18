// Accessors and refcounting on the COM wrappers (utccom.obj).
struct _GUID;

extern "C" void __stdcall AbortCompilerPass(int);

struct CC2 {
    struct XObjHandler6 {
        virtual long __stdcall OnCtrlC();
        virtual long __stdcall LoadPchObject(unsigned short *, unsigned long, unsigned long);
        virtual long __stdcall CodeGen(signed char, char **, void **, void **);
    };
    struct XObjFile2 {
        virtual long __stdcall FNative(int *);
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall Machine(unsigned short *);
    };
};

struct Page { char pad[0x24]; unsigned long field_24; };

struct CObjectContrib {
    Page *page;
    struct XObjectContrib {
        virtual long __stdcall ISection(unsigned long *);
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
    };
};

// @ 0x10224870 exact
long __stdcall CC2::XObjHandler6::OnCtrlC() { AbortCompilerPass(0); return 0; }

// @ 0x10224540 exact
long __stdcall CC2::XObjFile2::FNative(int *p) { volatile int *q = p; *q = 0; return 0; }

// @ 0x102246b0 exact
long __stdcall CC2::XObjFile2::Machine(unsigned short *p) { *p = 0x8664; return 0; }

// @ 0x10224620 exact
long __stdcall CObjectContrib::XObjectContrib::ISection(unsigned long *p)
{
    Page *page = *(Page **)((char *)this - 8);
    *p = page->field_24;
    return 0;
}

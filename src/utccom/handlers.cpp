// XObjHandler6 methods (utccom.obj).
void *__fastcall LtcgProcessIlObj(unsigned short *, unsigned long, unsigned long, unsigned long long);
void __fastcall LtcgInitCodegen();

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;
extern AccessControlled<int, ValidateNoWorkerWrite> FDoingCodeGen;

struct ILinkDataRO;

struct CC2 {
    struct XObjHandler6 {
        virtual long __stdcall LoadPchObject(unsigned short *, unsigned long, unsigned long);
        virtual long __stdcall CodeGen(int, unsigned short **, ILinkDataRO *, ILinkDataRO **);
    };
};

// @ 0x10224680 exact
long __stdcall CC2::XObjHandler6::LoadPchObject(
    unsigned short *name, unsigned long a, unsigned long b)
{
    FcvtcilLoadingPch.value = 1;
    LtcgProcessIlObj(name, a, b, 0);
    FcvtcilLoadingPch.value = 0;
    return 0;
}

// @ 0x10224350 exact
long __stdcall CC2::XObjHandler6::CodeGen(
    int c, unsigned short **a, ILinkDataRO *b, ILinkDataRO **d)
{
    FDoingCodeGen.value = 1;
    LtcgInitCodegen();
    void **vt = *(void ***)this;
    return ((long (__stdcall *)(void *, int, unsigned short **, ILinkDataRO *, ILinkDataRO **, void *))
        (vt[13]))(this, c, a, b, d, 0);
// COM handlers that forward into the LTCG object model.
extern int g_103e78bc;              // FDoingCodeGen
struct ILinkDataRO { virtual void f(); };
void __fastcall LtcgInitCodegen();
void __fastcall LtcgMarkImportedSyms(unsigned long long *, int);

namespace CC2 {
struct XObjHandler6 {
    virtual long __stdcall CodeGen2(int, unsigned short **, ILinkDataRO *, ILinkDataRO *, ILinkDataRO **);
};
}

// @ 0x102242f0 exact
long __stdcall CC2::XObjHandler6::CodeGen2(int a, unsigned short **b, ILinkDataRO *c, ILinkDataRO *d, ILinkDataRO **e)
{
    g_103e78bc = 1;
    LtcgInitCodegen();
    unsigned long long *out;
    unsigned int n;
    void **vt = *(void ***)d;
    long rc = ((long (__stdcall *)(void *, void **, void *))vt[3])(d, (void **)&out, &n);
    if (rc < 0)
        return 0x80004005;
    n >>= 3;
    LtcgMarkImportedSyms(out, n);
    void **vt2 = *(void ***)this;
    return ((long (__stdcall *)(void *, int, void *, void *, void *, void *))vt2[13])(this, a, b, c, e, 0);
}

// DPCDebugSSymbols::db_entry builds a per-function generator, emits it, then releases the sink.
#include "pool.h"
#include <new>

struct tagFUNC;
enum tagMEMPOOL { Pool8 = 8, Pool9 = 9 };
extern void __fastcall freemem(tagMEMPOOL);

namespace DebugInfoClasses {

class DPCDebugSSymbols;
class CDPCDbgInfoGenerator {
public:
    __declspec(nothrow) CDPCDbgInfoGenerator(tagFUNC *, DPCDebugSSymbols *const &);
    char filler[0x70];
    void GenerateProcSym();
    void EmitDebugInfo();
};

struct DebugSSymbols {
    virtual void f0();
    virtual void f1();
    virtual void f2();
};

class DPCDebugSSymbols : public DebugSSymbols {
public:
    void db_entry(tagFUNC *);
};

} // namespace DebugInfoClasses

template <int Pool, class T, class A1, class A2> T *__fastcall Allocate(A1 a1, A2 &&a2)
{
    char *p = getmem(Pool, sizeof(T));
    if (p) return new (p) T(a1, a2);
    return 0;
}

// @ 0x10240a80 exact
void DebugInfoClasses::DPCDebugSSymbols::db_entry(tagFUNC *f)
{
    typedef tagFUNC *FuncPtr;
    typedef DPCDebugSSymbols *const SymConstPtr;
    CDPCDbgInfoGenerator *gen = Allocate<8, CDPCDbgInfoGenerator, FuncPtr &, SymConstPtr>(f, static_cast<SymConstPtr &&>(this));
    gen->GenerateProcSym();
    gen->EmitDebugInfo();
    f2();
    freemem(Pool9);
    freemem(Pool8);
}

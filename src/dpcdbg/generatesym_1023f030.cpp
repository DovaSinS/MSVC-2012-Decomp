#include "fleet/optdbg_s038.h"

struct SYMTYPE {
    unsigned short reclen;
    unsigned short rectyp;
};

namespace CPPCollectionClasses {
template<>
struct Array<unsigned char, 1024, PooledMemoryAllocator<0> > : GrowableBuffer<PooledMemoryAllocator<0> > {
    unsigned char storage[1024];
    unsigned count;
    void Append(const unsigned char *const data, unsigned size);
};
}

namespace DebugInfoClasses {

class DPCDebugSSymbols : public DebugSOptimizedCodeSymbols {
public:
    char field_4[4];
    CPPCollectionClasses::Array<unsigned char, 1024, CPPCollectionClasses::PooledMemoryAllocator<0> > buffer;
    void UpdateOffset();
};

class CDPCDbgInfoGenerator : public OptDbg::CDbgInfoGenerator {
    DPCDebugSSymbols *dpcSymbols;
    void AppendSymbolBytes(const void *data, unsigned size)
    {
        static_cast<DPCDebugSSymbols *>(syms)->buffer.Append(static_cast<const unsigned char *>(data), size);
    }
protected:
    void GenerateSym(unsigned short, const SYMTYPE *);
};

// @ 0x1023f030 exact
void CDPCDbgInfoGenerator::GenerateSym(unsigned short, const SYMTYPE *sym)
{
    struct SymbolRecord {
        unsigned length;
        unsigned kind;
    } record;
    record.kind = 0x1152;
    AppendSymbolBytes(&sym->reclen, sizeof(sym->reclen));
    AppendSymbolBytes(&record.kind, sizeof(sym->rectyp));
    AppendSymbolBytes(sym + 1, sym->reclen - sizeof(sym->rectyp));
    dpcSymbols->UpdateOffset();
}
}

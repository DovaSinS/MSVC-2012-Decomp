// build: /GS
#include "fleet/optdbg_s038.h"
#include <string.h>
#pragma intrinsic(strlen)

#pragma pack(push, 1)
struct LocalSymHeader {
    unsigned short length;
    unsigned short kind;
    unsigned long type;
    CV_LVARFLAGS flags;
};
#pragma pack(pop)

namespace CPPCollectionClasses {
template <>
struct Array<unsigned char, 1024, PooledMemoryAllocator<0> >
    : GrowableBuffer<PooledMemoryAllocator<0> > {
    unsigned char storage[1024];
    unsigned count;
    void Append(const unsigned char *const, unsigned);
};
}

namespace DebugInfoClasses {
typedef CPPCollectionClasses::Array<unsigned char, 1024,
    CPPCollectionClasses::PooledMemoryAllocator<0> > SymbolBuffer;
struct SymbolStream : DebugSOptimizedCodeSymbols {
    unsigned field_4;
    SymbolBuffer buffer;
};
class DPCDebugSSymbols {
public:
    void UpdateOffset();
};
class CDPCDbgInfoGenerator : public OptDbg::CDbgInfoGenerator {
    DPCDebugSSymbols *dpcSymbols;
protected:
    void GenerateLocalSym(unsigned short, unsigned long, CV_LVARFLAGS, const char *);
};

// @ 0x1023ee70 exact
void CDPCDbgInfoGenerator::GenerateLocalSym(unsigned short kind, unsigned long type,
                                           CV_LVARFLAGS flags, const char *name)
{
    unsigned nameSize = strlen(name) + 1;
    LocalSymHeader record = {};
    record.length = static_cast<unsigned short>(sizeof(record) - sizeof(record.length) + nameSize);
    record.kind = 0x113e;
    record.type = type;
    record.flags = flags;
    static_cast<SymbolStream *>(syms)->buffer.Append(reinterpret_cast<const unsigned char *>(&record), sizeof(record));
    static_cast<SymbolStream *>(syms)->buffer.Append(reinterpret_cast<const unsigned char *>(name), nameSize);
    dpcSymbols->UpdateOffset();
}
}

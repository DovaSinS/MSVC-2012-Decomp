// Helper functions of the DPC emitter.
#include "fleet/tuple_s015.h"
#include <map>

struct GroupSharedSymMap {
    std::map<unsigned char *, tagSYM *> field_0;
    void AddGroupSharedVarMapping(unsigned char *key, tagSYM *sym);
};

// @ 0x1022ac80 open schedule: the compiler moves the load of the tree pointer past the pair stores, the original loads it first
void __thiscall GroupSharedSymMap::AddGroupSharedVarMapping(unsigned char *key, tagSYM *sym)
{
    field_0.insert(std::pair<unsigned char *, tagSYM *>(key, sym));
}

namespace folder_encoder_details {
struct EncodedData {
    bool Decode();
};
struct EncodedFileInfo {
    char field_0[0xa];
    char *name;
    const char *GetFileName();
};
}

// (also written as 0x10234160 in src/p2dpc/fileinfo.cpp, exact there; that one counts)
const char *folder_encoder_details::EncodedFileInfo::GetFileName()
{
    if (((EncodedData *)this)->Decode())
        return *(char **)((char *)this + 0xa);
    return 0;
}

class DPCCodeEmitter {
protected:
    void GenArrayUse(Tuple *t, unsigned int index, int size);
};

extern void __stdcall GenArrayUse(void *self, Tuple *t, unsigned int index, int size);

// @ 0x1022d3c0 open other: the multiple stack arguments and the recursive call differ in ordering from the original
void DPCCodeEmitter::GenArrayUse(Tuple *t, unsigned int index, int size)
{
    ::GenArrayUse(this, t, index, size);
}

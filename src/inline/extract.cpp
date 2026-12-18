// Extracting a function's size estimate from its call-graph node.
#include "fleet/tuple_s012.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct TlsState {
    char pad_0[0x850];
    void *field_850;
    char pad_854[0xdd24 - 0x854];
    void *field_dd24;
    char pad_dd28[0x1073c - 0xdd28];
    int field_1073c;
};
extern __declspec(thread) TlsState tls_0;

struct tagSYMBOL;
struct tagCALLGRAPHNODE {
    char pad_0[4];
    tagSYMBOL *sym;                             // +4
    char pad_8[0xbb - 8];
    int field_bb;                               // +0xbb
};

struct ProfileState {
    char pad_0[0x398];
    unsigned char flag_398;
};

// @ 0x1010af20 open regalloc: the original keeps the node in ecx and the TLS base in edx; the build swaps them
int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node)
{
    if (NoCodeGenPass.value)
        return *(int *)((char *)node + 0xbb);
    if (((ProfileState *)tls_0.field_850)->flag_398 & 2)
        return *(int *)((char *)node + 0xbb);
    void *p;
    if (tls_0.field_1073c) {
        p = *(void **)((char *)tls_0.field_dd24 + 0x58);
        if (!(*(int *)((char *)p + 0xfc) & 0x40000))
            return *(int *)((char *)node + 0xbb);
    } else {
        p = *(void **)((char *)node->sym + 0x58);
    }
    return *(int *)((char *)p + 0x84);
}

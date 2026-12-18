// Installing the inline-decision constants into the thread-local state.
#include "fleet/tuple_s012.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

struct tagINLINECONSTS { int values[0x30]; };
extern tagINLINECONSTS InlWvmConsts, InlNativeByteConsts, InlNativeConsts;

struct TlsState {
    char pad_0[0x850];
    void *field_850;
    char pad_854[0xdd24 - 0x854];
    void *field_dd24;
    char pad_dd28[0xeae4 - 0xdd28];
    tagINLINECONSTS consts;
};
extern __declspec(thread) TlsState tls_0;

struct ProfileState {
    char pad_0[0x398];
    unsigned char flag_398;
};

// @ 0x10093be0 forced 0,2,4,5,1/3
void __fastcall InlSetConsts()
{
    tagINLINECONSTS *src;
    if (((ProfileState *)tls_0.field_850)->flag_398 & 2) {
        src = &InlWvmConsts;
    } else {
        src = &InlNativeConsts;
        if (PogoMasterFlag.value) {
            if (*(int *)((char *)*(void **)((char *)tls_0.field_dd24 + 0x58) + 0xfc) & 0x40000)
                src = &InlNativeByteConsts;
        } else {
            src = &InlNativeByteConsts;
        }
    }
    for (int i = 0; i < 0x2f; ++i)
        tls_0.consts.values[i] = src->values[i];
}

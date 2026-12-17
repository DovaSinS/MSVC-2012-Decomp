// The old allocator's pass over a function's tuples.
#include "regasg.h"
#include "tuple.h"

extern "C" void *__cdecl memset(void *, int, unsigned);
void __fastcall RegBuildConflict(tagFUNC *);
void __fastcall RegBuildGlobalConflict(tagFUNC *);
void __fastcall RegAssignSrcs(Tuple *);
void __fastcall RegAssignDsts(Tuple *);
void __fastcall RegResetRegMap(Tuple *);
struct tagBV;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __cdecl freemem(void *);

// ?FWvmSafe@@3V?$AccessControlled@HVValidateNoWorkerWrite@@@@A at 0x103f99a4.
extern int g_103f99a4;

// @ 0x101e3d40 open schedule: the original schedules `mov ecx,func` between the last cmp and jne, and keeps the
// result of the final BvAllocPbv in a push/pop around freemem; the build emits a plain call sequence
void __fastcall RegSimpleAssignBody(tagFUNC *func)
{
    memset(tls_0.regmap, 0, 0x580);
    void **sbv = tls_0.sbv;
    for (int i = 0x15f; i; --i) {
        tagBV *bv = BvAllocPbv(MEMPOOL_DEFAULT);
        *((unsigned char *)bv + 4) = 9;
        *sbv = bv;
        ++sbv;
    }
    bool useGlobal = tls_0.field_dcf4 != 0 && !g_103f99a4 && !tls_0.field_f6d8 && !tls_0.field_da24;
    if (useGlobal)
        RegBuildGlobalConflict(func);
    else
        RegBuildConflict(func);
    Tuple *t = *(Tuple **)(*(void ***)((char *)func + 8));
    t = *(Tuple **)((char *)t + 0x1c);
    for (; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            unsigned short line = *(unsigned short *)((char *)t + 0x20);
            tls_0.field_dcbc = line;
            line = *(unsigned short *)((char *)t + 0x20);
            if (line)
                tls_0.field_dcb0 = line + *(int *)((char *)func + 0x48);
            RegAssignSrcs(t);
            RegAssignDsts(t);
        } else if (t->kind == KIND_BLOCK && tls_0.field_dcf4 && !g_103f99a4 &&
                   !tls_0.field_da24) {
            RegResetRegMap(t);
        }
    }
    freemem((void *)BvAllocPbv(MEMPOOL_DEFAULT));
}

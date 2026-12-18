#include "fleet/pogo_s021.h"

// @ 0x10201500 open other: not yet reconstructed
void __fastcall PogoAddBranchStatus(tagPOGOCALLSITE *site, unsigned a, unsigned b, POGOBRANCHTYPE type, POGOBRANCHSTATUS status, int flag)
{
}

// @ 0x10202470 open other: not yet reconstructed
int __fastcall PogoBiasedBranch(Tuple *t, int bias)
{
    return 0;
}

// @ 0x102035a0 open other: not yet reconstructed
void __fastcall PogoCreateFinalOrder(tagSYMLIST **out)
{
}

// @ 0x102035f0 open other: not yet reconstructed
void __fastcall PogoDatabaseInit(unsigned short *name)
{
}

// @ 0x10203c80 open other: not yet reconstructed
void __fastcall PogoEngageProbabilityMode(tagFUNC *func, int on)
{
}

// @ 0x102045a0 open other: not yet reconstructed
void __fastcall PogoInlineWarn(tagFUNC *func, Tuple *t, char *name)
{
}

// @ 0x10204c60 open other: not yet reconstructed
unsigned long __fastcall PogoLineNumber(tagFUNC *func, Tuple *t)
{
    return 0;
}

// @ 0x10204d30 open other: not yet reconstructed
void __fastcall PogoLoopRecogDone(tagFUNC *func)
{
}

// @ 0x10205c70 open other: not yet reconstructed
void __fastcall PogoPreLower(tagFUNC *func)
{
}

// @ 0x10204210 open other: not yet reconstructed
tagSYMBOL *__fastcall PogoGenInternalCall(Tuple *t, tagSYMBOL *sym)
{
    return 0;
}

// @ 0x10205d70 open other: not yet reconstructed
int PogoPrint(int level, const char *fmt, ...)
{
    return 0;
}

// @ 0x10206310 open other: not yet reconstructed
void __fastcall PogoProbeExceptEntry(tagFUNC *func, Tuple *t)
{
}

// @ 0x10206f10 open other: not yet reconstructed
void __fastcall PogoReadPBI()
{
}

// @ 0x10207090 open other: not yet reconstructed
void __fastcall PogoRecordDynInstr(tagFUNC *func)
{
}

// @ 0x102072a0 open other: not yet reconstructed
tagPROBEINFO *__fastcall sub_102072a0(tagPROBEINFO *pi, Tuple *t, POGOBRANCHTYPE type, unsigned flag)
{
    return 0;
}

// @ 0x10207330 open other: not yet reconstructed
void __fastcall PogoSetBranchProb(Tuple *t)
{
}

// @ 0x10207a40 open other: not yet reconstructed
void __fastcall PogoTupRemove(Tuple *t)
{
}

// @ 0x10207180 open other: not yet reconstructed
void __fastcall PogoRemoveLoopBranchReferences(Tuple *t)
{
}

// @ 0x10207440 open other: not yet reconstructed
void __fastcall PogoSetDontExpandIntrin(tagFUNC *func)
{
}

// @ 0x10207830 open other: not yet reconstructed
void __fastcall PogoTupCopy(Tuple *a, Tuple *b, int flag)
{
}

// @ 0x10207890 open other: the original forms the TLS address with add eax,8 then [eax+0x10734], the build uses a single [eax+0x1073c]
void __fastcall PogoTupInvertCBranch(Tuple *t)
{
    if (tls_1073c != 2)
        return;
    PogoProbeData *p = (PogoProbeData *)t->field_28;
    if (!p)
        return;
    __int64 a = *( __int64 *)((char *)p + 0x20);
    __int64 b = *( __int64 *)((char *)p + 0x28);
    *( __int64 *)((char *)p + 0x20) = b;
    *( __int64 *)((char *)p + 0x28) = a;
    *( __int64 *)((char *)p + 0x30) = 100000000 - *( __int64 *)((char *)p + 0x30);
}

// @ 0x102079e0 open other: not yet reconstructed
int __fastcall PogoTupNeedsValueProbe(Tuple *t)
{
    return 0;
}

// @ 0x10207d20 open other: not yet reconstructed
void __fastcall PogoTupRemoveProbe(Tuple *t)
{
}

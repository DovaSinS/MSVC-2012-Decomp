#include "invasion.h"

struct tagSBVNEXTPOS { int fields[3]; };
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void ECGGetInvadingTypesFromEntryPoint(tagSYMBOL *, tagBV *);
void ECGInvasionAnalysisProcessGlobals();
int EntryFilterFunction(tagSYMBOL *, tagRICHTYPE *);
void ECGGetVirtualMemberFunctions(tagBV *, tagBV *, int (*)(tagSYMBOL *, tagRICHTYPE *));
tagSYMBOL *ModL2SymLook(unsigned long);
void ECGAddExternalOutParameter(tagSYMBOL *, int, tagCALLGRAPHNODE *, unsigned short);

// @ 0x10052e00 open 87% frame: reserves 12 bytes for the iterator instead of 16 and delays saving esi
void ECGGetInvadingTypesFromEntryPoints(tagBV *symbols, tagBV *types)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i; (i = SbvNextEx(symbols, &pos)) != -1; symbols = 0) {
        tagSYMBOL *symbol = TypeSystem::builder.value->LookUpSymbol(i);
        ECGGetInvadingTypesFromEntryPoint(symbol, types);
        if (symbol->node && symbol->node->types->invading)
            SbvOr(types, symbol->node->types->invading);
    }
}

// @ 0x101a0b90 forced 0,5,1,2,4,3,6
void ECGInvasionAnalysisPartOne()
{
    ECGInvasionAnalysisProcessGlobals();
    SbvOr(g_103e72a0, g_103e72a4);
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if ((node->flags_fc & 0xc) && node->types->invading)
            SbvOr(g_103e7290, node->types->invading);
    }
    ECGGetInvadingTypesFromEntryPoints(g_103e72a0, g_103e7290);
}

// @ 0x1013a7e0 forced 0,5,1,2,3,4,6
void ECGGetEntryPointsFromEscapingTypes(tagBV *types, tagBV *entries)
{
    ECGGetVirtualMemberFunctions(g_103e7294, entries, EntryFilterFunction);
    tagSBVNEXTPOS pos;
    for (unsigned long i = SbvNextEx(g_103e72a4, &pos); i != -1; i = SbvNextEx(0, &pos)) {
        tagRICHTYPE *type = TypeSystem::builder.value->LookUpSymbol(i)->type;
        if (type && SbvTestBit(types, type->id))
            SbvSetBit(entries, i);
    }
}

// @ 0x101a0e20 open 95% layout: the first SbvNextEx call is duplicated before the loop instead of sharing the test
void ECGInitializeExternalOutParameters(tagBV *symbols)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i; (i = SbvNextEx(symbols, &pos)) != -1; symbols = 0) {
        tagSYMBOL *symbol = ModL2SymLook(i);
        if (!symbol->type)
            continue;
        Signature *sig = symbol->type->signature;
        int index = 0;
        Parameter *param = sig->parameters;
        if (sig->field_d == 1)
            param = param->next;
        for (; param; param = param->next) {
            ++index;
            if ((param->kind > 3 || param->kind < 2) && TypeSystem::IsPointerToPointerToVoid(param->type))
                ECGAddExternalOutParameter(symbol, index, 0, 0);
        }
    }
}

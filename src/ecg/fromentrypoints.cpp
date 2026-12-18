struct tagBV;
struct tagRICHTYPE;
struct tagSBVNEXTPOS {
    int fields[3];
};
struct tagSYMBOL {
    char field_0[0x30];
    tagRICHTYPE *type;
};
namespace TypeSystem {
class Builder {
public:
    tagSYMBOL *LookUpSymbol(unsigned long number);
};
}
extern TypeSystem::Builder *g_103f33b8;
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *type, tagBV *types, int);
void ECGGetInvadingTypesFromEgressType(tagRICHTYPE *type, tagBV *types, tagRICHTYPE *(*closure)(tagRICHTYPE *, tagBV *, int));

// Collects the types that can escape through the entry points.
// @ 0x10052dc0 forced 0,4,1,2,3,5
void ECGGetEscapingTypesFromEntryPoints(tagBV *symbols, tagBV *types)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i = SbvNextEx(symbols, &pos); i != -1; i = SbvNextEx(0, &pos)) {
        tagRICHTYPE *type = g_103f33b8->LookUpSymbol(i)->type;
        if (type)
            ECGGetInvadingTypesFromEgressType(type, types, ECGInvasionAnalysisGetEscapingTypeClosure);
    }
}

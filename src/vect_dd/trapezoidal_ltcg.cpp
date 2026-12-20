// build: ltcg
// DD_TrapezoidalAnalysis (vect_dd.obj), moved from vect_dd/loops.cpp. The whole-program link knows that
// DD_TrapezoidalAnalysisHelper never reads its first two arguments (func, loop), so the original sets neither ecx nor
// edx for the two calls. The helper below stands in for the real one (0x10164820, 760 bytes, not started): like it,
// it reads only the bound and the out pointer.
#include "vect.h"

enum tagMEMPOOL { DependencePool = 0x21 };
char *getmem(unsigned pool, unsigned size);

class DataDependence {
    static void DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *, Coefficient **);
    static Tuple *DD_TrapezoidalAnalysis(tagFUNC *, Tuple *);
};

__declspec(noinline) void DataDependence::DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *bound,
                                                                       Coefficient **coeffs)
{
    *coeffs = 0;
    if (bound->kind == 7)
        *coeffs = (Coefficient *)getmem(DependencePool, 0x1c);
}

// @ 0x101647f0 exact
Tuple *DataDependence::DD_TrapezoidalAnalysis(tagFUNC *func, Tuple *loop)
{
    VectInfo *info = (VectInfo *)loop->field_3c;
    DD_TrapezoidalAnalysisHelper(func, loop, info->lowerBound, &info->lowerCoefficients);
    info = (VectInfo *)loop->field_3c;
    DD_TrapezoidalAnalysisHelper(func, loop, info->upperBound, &info->upperCoefficients);
    return ((VectInfo *)loop->field_3c)->sibling;
}

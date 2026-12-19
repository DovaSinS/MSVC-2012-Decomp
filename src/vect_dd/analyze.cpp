// build: ltcg /Ob1
#include "vect.h"

class DataDependence {
    static int DD_AnalyzeSubscripts(Subscript *, Subscript *, char []);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *);
};

// Keep the level lookup visible so LTCG can preserve the count in edx.
int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return ((VectInfo *)loop->field_3c)->level;
}

static __forceinline bool ContainsLevel(char *levels, int count, int level)
{
    for (int i = 0; i < count; ++i)
        if (levels[i] == level)
            return true;
    return false;
}

// @ 0x100ece90 forced 0,1,2,4,5,6,11,12,13,3,7,8,9,10
int DataDependence::DD_AnalyzeSubscripts(Subscript *left, Subscript *right, char levels[])
{
    Coefficient *a = left->coefficients;
    Coefficient *b = right->coefficients;
    int count = 0;
    for (; a; a = a->next)
        if (a->iv)
            levels[count++] = (char)DD_DeriveDoLoopLevelFromIv(a->iv);
    for (; b; b = b->next) {
        if (!b->iv)
            continue;
        int level = DD_DeriveDoLoopLevelFromIv(b->iv);
        if (!ContainsLevel(levels, count, level))
            levels[count++] = (char)level;
    }
    return count;
}

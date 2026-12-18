struct FactorInfo {
    char field_0[8];
    int uses;
    int cost;
};
class Tuple {
public:
    char field_0[0x14];
    FactorInfo *info;
};
Tuple *FactGetFactor(Tuple *t);

// Sorts factors by what they save, the largest first. Both products use the cost of the first.
// @ 0x100aec00 forced 0,2,3,1
int FactCmpUseCount(Tuple *a, Tuple *b)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    int first = (x->info->uses - 1) * x->info->cost;
    int second = (y->info->uses - 1) * x->info->cost;
    if (first > second)
        return -1;
    return first != second;
}

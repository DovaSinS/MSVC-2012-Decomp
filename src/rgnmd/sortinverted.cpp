struct tagREGION {
    char field_0[0x38];
    int number;
};
int RgnIs1ContainedBy2(tagREGION *inner, tagREGION *outer);

// qsort order for try regions: an inner region before the one around it, then by number.
// @ 0x101ae570 forced 0,2,4,6,7,3,5,1
int __cdecl RgnMdTrySortInvertedNesting(const void *a, const void *b)
{
    tagREGION *first = *(tagREGION **)a;
    tagREGION *second = *(tagREGION **)b;
    if (first == second)
        return 0;
    if (RgnIs1ContainedBy2(first, second))
        return -1;
    if (RgnIs1ContainedBy2(second, first))
        return 1;
    return first->number - second->number;
}

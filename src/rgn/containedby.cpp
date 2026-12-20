struct tagREGION {
    int field_0;
    int kind;
    char field_8[8];
    tagREGION *parent;
};
__forceinline tagREGION *ParentOf(tagREGION *r)
{
    if (r->kind == 2 || r->kind == 3 || r->kind == 7)
        return r->parent;
    return r->parent->parent;
}

// 1 when a region is inside another one, or is the same.
// @ 0x101036f0 forced 0,1,2,15,3,7,8,9,13,14,16,17,4,5,6,10,11,12
int RgnIs1ContainedBy2(tagREGION *inner, tagREGION *outer)
{
    if (!inner || !outer)
        return 0;
    while (inner) {
        if (inner == outer || ParentOf(inner) == outer)
            return 1;
        inner = ParentOf(inner);
    }
    return 0;
}

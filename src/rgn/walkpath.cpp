class Tuple;
struct tagREGION {
    int field_0;
    int kind;
    char field_8[8];
    tagREGION *parent;
};

// Calls `visit` for every region on the way out from one region to another.
// @ 0x10106030 forced 0,7,1,2,6,8,3,4,5
void RgnWalkRegionPath(Tuple *t, tagREGION *from, tagREGION *to, void (*visit)(Tuple *, tagREGION *))
{
    tagREGION *r = from;
    while (r && r != to) {
        visit(t, r);
        if (r->kind == 2 || r->kind == 3 || r->kind == 7)
            r = r->parent;
        else
            r = r->parent->parent;
    }
}

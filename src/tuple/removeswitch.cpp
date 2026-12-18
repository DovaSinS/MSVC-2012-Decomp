class Tuple {
    char field_0[0x40];
    Tuple *cases;
public:
    static void FreeList(Tuple *list);
    static void Remove(Tuple *t, int how);
    static void RemoveSwitch(Tuple *t);
};

// Removes a switch together with its list of cases.
// @ 0x10155870 exact
void Tuple::RemoveSwitch(Tuple *t)
{
    FreeList(t->cases);
    t->cases = 0;
    Remove(t, 0);
}

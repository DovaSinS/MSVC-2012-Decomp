struct tagBV;
struct LoopInfo {
    char field_0[0x30];
    unsigned long number;
};
class Tuple {
public:
    char field_0[0x3c];
    LoopInfo *loop;
};
struct tagDDSortedReferences {
    char field_0[8];
    tagBV *reads;
    tagBV *writes;
};
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// True when a reference of the loop is in one of the two sets.
// @ 0x10167e20 forced 0,2,3,4,6,1,5
bool DD_SomeReferenceAppearsInLoop(Tuple *t, tagDDSortedReferences &refs)
{
    tagBV *reads = refs.reads;
    tagBV *writes = refs.writes;
    return (writes && SbvTestBit(writes, t->loop->number)) || (reads && SbvTestBit(reads, t->loop->number));
}

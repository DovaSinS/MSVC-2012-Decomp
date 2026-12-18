// Two-level jump table decision.
// @ 0x10155540 open schedule: val/seen loads and the count increment are scheduled differently, and the zero flag test uses dl instead of an immediate 0
class Tuple {
public:
    char pad[0x24];
    unsigned char field_24;
    char pad2[0x40 - 0x25];
    void *field_40;
};
struct CaseNode {
    void *field_0;
    CaseNode *next;
    char pad[8];
    int field_10;
    int field_14;
    Tuple *t;
};
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

int __fastcall SwMdTwoLevelJumpTable(Tuple *t)
{
    Tuple *p = t;
    int val = 0;
    int one = 1;
    CaseNode *node = (CaseNode *)p->field_40;
    for (; node; node = node->next)
        node->t->field_24 = 0;

    int count = 0;
    CaseNode *first = (CaseNode *)p->field_40;
    if (first) {
        Tuple *seen = first->t;
        val = first->field_14;
        if (seen->field_24 == 0) {
            for (node = first; node; node = node->next) {
                ++count;
                seen->field_24 = one;
            }
        }
    }
    val += one - ((CaseNode *)p->field_40)->field_10;
    if (count >= 0x100)
        return 0;
    unsigned scaled = (unsigned)val * 4;
    unsigned limit = (unsigned)val + (count + 4) * 4;
    unsigned idx = tls_index;
    char *tls = *(char **)(__readfsdword(0x2c) + idx * 4);
    if (*(int *)(tls + 0xdd08) != 0)
        limit += 0x19;
    return limit < scaled;
}

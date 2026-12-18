// Dead-store elimination: propagate the live-in bits round a flow graph until nothing changes.
struct DdsFlow {
    DdsFlow *next;                              // 0
    char pad_4[8];                              // 4
    struct DdsNode *target;                     // 0xc
};

struct DdsNode {
    char pad_0[4];                              // 0
    DdsNode *next;                              // 4
    char pad_8[4];                              // 8
    DdsFlow *flows;                             // 0xc
    char pad_10[0x20];                          // 0x10
    unsigned field_30;                          // 0x30: initial live set
    unsigned mask;                              // 0x34: bits not to propagate
    unsigned live;                              // 0x38: live out
    unsigned field_3c;                          // 0x3c: last live in
};

struct DdsContainer {
    DdsNode *first;                             // 0
    DdsNode *head;                              // 4: the list this function walks
};

struct tagFUNC {
    char pad_0[8];                              // 0
    DdsContainer *field_8;                      // 8
};

// @ 0x1017af90 forced 0,1,2,3,4,5,6,7,8,10,11,12,9
void __fastcall NColDdsPropagateLiveness(tagFUNC *func)
{
    DdsContainer *g = func->field_8;
    for (DdsNode *n = g->head; n; n = n->next) {
        unsigned init = n->field_30;
        n->field_3c = 0;
        n->live = init;
    }
    int changed;
    do {
        changed = 0;
        for (DdsNode *n = func->field_8->head; n; n = n->next) {
            unsigned live = 0;
            for (DdsFlow *f = n->flows; f; f = f->next)
                live |= f->target->live;
            unsigned next = (live & ~n->mask) | n->live;
            if (next != n->live || live != n->field_3c) {
                n->field_3c = live;
                n->live = next;
                changed = 1;
            }
        }
    } while (changed == 1);
}

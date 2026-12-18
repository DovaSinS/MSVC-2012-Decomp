// Single-use copy propagation definitions (globopt.obj).
class Tuple {
public:
    char field_0[8];
    int opcode;                                     // 0x08
    char field_c[0x19];
    unsigned char field_25;                         // 0x25: kind of use found by copy propagation
    char field_26[0xa];
    Tuple *dst;                                     // 0x30 (read: 0x34 of a use)
    Tuple *field_34;                                // 0x34
};

struct tagGOPTLIST {
    tagGOPTLIST *next;                              // 0x00
    Tuple *tuple;                                   // 0x04
    Tuple *def;                                     // 0x08
};

struct tagSYM {
    char field_0[0x5c];
    tagGOPTLIST *uses;                              // 0x5c
    tagGOPTLIST *field_60;                          // 0x60
};

void __fastcall GoptListFree(tagGOPTLIST **list);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *__fastcall GoptListAddUnique(tagGOPTLIST *list, Tuple *item);
int __fastcall ItfTotalInterf(Tuple *a, Tuple *b);

// @ 0x101a7ba0 open layout: same calls and operands; the original places the unique-use block and the use loop in the cold area and pushes esi in the prologue, ours falls into the unique block and pushes esi later; not proven with c2force
void __fastcall GoptSingleUseCpropDef(tagSYM *sym, Tuple *def, Tuple *use, unsigned char unique)
{
    if (unique) {
        sym->uses = GoptListAddUnique(sym->uses, use);
        sym->uses->def = def;
        return;
    }
    for (tagGOPTLIST *n = sym->uses; n; n = n->next) {
        Tuple *t = n->tuple;
        if (!ItfTotalInterf(def, t->field_34))
            t->field_25 = 0xb;
    }
    GoptListFree(&sym->uses);
    GoptListFree(&sym->field_60);
    if (use->opcode != 0x510)
        use->field_25 = 0xb;
    sym->uses = GoptListPush(sym->uses, use);
    sym->uses->def = def;
}

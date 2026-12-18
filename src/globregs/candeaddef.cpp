// Removing dead definitions, for the global-register pass.

class Tuple;
struct tagSYM;
struct tagBLOCK;

int __fastcall IsSymRefd(tagSYM *sym, tagBLOCK *block);
void __fastcall Remove(Tuple *t);
Tuple *__fastcall MakeExcept(int code, void *arg);
void __fastcall AppendSrc(Tuple *t, Tuple *src);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

struct DeadTuple {
    void *vtable;                                   // 0x0
    DeadTuple *next;                                // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    char pad_d[0xc];
    tagBLOCK *block;                                // 0x18
    DeadTuple *ud_link;                             // 0x1c
    char pad_20[4];
    tagSYM *sym;                                    // 0x24
    DeadTuple *field_28;                            // 0x28
    DeadTuple *field_30;                            // 0x30
    DeadTuple *src;                                 // 0x34
};

// @ 0x101a6130 open other: the original walks t->field_30 and flags one kind-1 definition with a kind-2 source, calls IsSymRefd and either Remove or builds a 0x577 except node; its rare blocks are moved to a cold area while this build lays them inline, and several operands and the saved-register set differ
int __fastcall CanRemoveDeadDef(Tuple *t)
{
    DeadTuple *first = (DeadTuple *)((DeadTuple *)t)->field_30;
    DeadTuple *t1 = first;
    while (t1) {
        unsigned char kind = t1->kind;
        if (((2u << (kind & 0x1f)) & 0x7e) && !(t1->ud_link->opcode & 0x100) && kind == 1) {
            DeadTuple *other = t1->field_28;
            if (other && other->kind != kind) {
                if (other->kind == 2) {
                    if (IsSymRefd(t1->sym, ((DeadTuple *)t)->block))
                        t1 = t1->next;
                    else
                        return 0;
                } else {
                    return 0;
                }
            }
        }
        t1 = t1->next;
    }
    DeadTuple *t2 = first;
    while (t2) {
        if (t2->kind == 1) {
            DeadTuple *other = t2->field_28;
            if (other) {
                if (other->kind == 1)
                    Remove((Tuple *)t2);
            } else {
                Tuple *ex = MakeExcept(0x577, t2->field_30);
                AppendSrc(ex, (Tuple *)t2);
                InsertAfter((Tuple *)t2, ex);
            }
        }
        t2 = t2->next;
    }
    return 1;
}

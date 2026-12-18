// Target-specific scheduling: moving the prologue and epilogue tuples of a function into place.
#include "symtab.h"

struct Tuple {
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    int field_10;
    int field_14;
    Tuple *field_18;
    Tuple *field_1c;
    Tuple *field_20;
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    Tuple *field_34;
};

// func+8 points at a pair of lists; each list node holds the tuple chain at +0x1c.
struct FuncNode {
    char pad[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *at_20;                   // 0x20
};
struct FuncLists {
    FuncNode *head;                 // 0
    FuncNode *tail;                 // 4
};
struct FuncFlags { unsigned char byte; };

extern int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) Tuple *tls_11c54;
extern __declspec(thread) Tuple *tls_11c58;
extern __declspec(thread) Tuple *tls_11c5c[10];
extern __declspec(thread) int tls_11cac;
extern __declspec(thread) int tls_113f4;

void __fastcall Unlink(Tuple *t);
void __fastcall InsertAfter(Tuple *at, Tuple *t);
void __fastcall InsertBefore(Tuple *at, Tuple *t);

static FuncLists *lists(tagFUNC *func)
{
    return *(FuncLists **)((char *)func + 8);
}

// Restore the original prologue and epilogue tuples after scheduling.
// @ 0x10196210 open layout: the body walks the first list for a tuple whose opcode is not 0x595 (at most 30 steps), unlinks it and inserts it after the saved tuple, then does the same for the 0x597 tail and the recorded tuple array; the original's cold assert and rare blocks are placed away from the hot path, which source alone cannot reproduce.
void __fastcall SchmdRestoreProEpi(tagFUNC *func)
{
    if (tls_1073c == 1)
        return;
    if (((FuncFlags *)((char *)func + 0x5c))->byte & 1)
        return;
    Tuple *t = lists(func)->head->first->next;
    int steps = 0;
    while (t && t->opcode == 0x595 && steps < 30) {
        t = t->next;
        steps++;
    }
    if (steps < 30 && t) {
        Unlink(t);
        InsertAfter(tls_11c54, t);
    }
    if (!tls_11c58)
        return;
    Tuple *tail = lists(func)->tail->at_20->field_18;
    while (tail && tail->opcode != 0x597)
        tail = tail->field_18;
    if (tail) {
        Unlink(tail);
        InsertBefore(tls_11c58, tail);
    }
    if (tls_11cac > 0 && tls_11c54 == tls_11c5c[0]) {
        for (int i = 0; i < tls_11cac; i++) {
            Unlink(tls_11c5c[i]);
            InsertAfter(tls_11c54, tls_11c5c[i]);
        }
    }
}

// Lay out the prologue and epilogue tuples before scheduling.
void __fastcall SchmdAdjustProEpi(tagFUNC *func);

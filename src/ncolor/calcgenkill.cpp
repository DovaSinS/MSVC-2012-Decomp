// Computing the gen and kill bit sets for duplicate-spill candidate symbols.
#include "fleet/tuple_s003.h"

struct tagFUNC { char pad[8]; void *field_8; };
struct Cand {
    Cand *next;                                         // 0
    char pad[0x1c];
    void *field_1c;                                     // 1c
    void *field_20;                                     // 20
    unsigned gen;                                       // 30
    unsigned kill;                                      // 34
};
struct Sym {
    char pad[0xd];
    unsigned char flag_d;                               // d
    char pad2[0x22];
    Tuple *field_30;                                    // 30
    Tuple *field_34;                                    // 34
    Sym *field_18;                                      // 18
};

extern "C" {
    unsigned __fastcall sub_1017a6c0(Tuple *, int);                                         // NColDdsGetLeafBits
}

// @ 0x1017a600 open regalloc: the original holds the candidate in esi, the gen and kill sets in ecx and ebx and the symbol walk in edi across the nested loops, with four stack locals; this compiler assigns these to different registers and needs a different frame, and lays the profile-selected blocks out in a different order.
void __fastcall NColDdsCalcGenKill(tagFUNC *func)
{
    Cand *cand = *(Cand **)((char *)func + 8);
    while (cand) {
        Sym *first = *(Sym **)((char *)cand + 0x20);
        Sym *end = (Sym *)cand->field_1c;
        unsigned gen = 0, kill = 0;
        Sym *s = first;
        while (s != end) {
            if (s->flag_d & 1) {
                Tuple *t = s->field_34;
                while (t) {
                    unsigned bits = sub_1017a6c0(t, 0);
                    gen |= bits;
                    kill &= ~bits;
                    t = *(Tuple **)((char *)t + 4);
                }
            }
            Tuple *t = s->field_30;
            while (t) {
                kill |= sub_1017a6c0(t, 0);
                t = *(Tuple **)((char *)t + 4);
            }
            s = s->field_18;
        }
        cand->kill = kill;
        cand->gen = gen;
        cand = cand->next;
    }
}

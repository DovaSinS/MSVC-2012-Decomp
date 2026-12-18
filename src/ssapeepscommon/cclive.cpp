// Condition-code liveness check: does any later tuple conflict with the live condition codes?
#include <intrin.h>

struct tagSYM;
extern int g_10304a04;   // __tls_index

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char pad[0x12];                 // 0x0e..0x1f
    static Tuple *__fastcall FindSrcRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
};

// @ 0x1008e130 open schedule: the original loads tls_index just after the empty-list guard; this compiler hoists it above the guard and sinks the register pushes into the two paths
int __fastcall PpCcLiveAtTuple(Tuple *t)
{
    int idx = g_10304a04;
    Tuple *p = t->next;
    if (!p)
        return 0;
    do {
        if (p->kind == 0x1a)
            return 0;
        if (p->flags & 1) {
            char *base = *(char **)(__readfsdword(0x2c) + idx * 4);
            char *state = *(char **)(base + 0x113f4);
            tagSYM *sym = (tagSYM *)(state + 0x89e4);
            if (Tuple::FindSrcRegInterf(p, sym))
                return 1;
            if (Tuple::FindDstRegInterf(p, sym))
                return 0;
        }
        p = p->next;
    } while (p);
    return 0;
}

#include <stddef.h>

class Tuple;
struct tagSYM;

struct tagPPSSAWORKLIST {
    unsigned count;
    Tuple *items[100];
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    unsigned field_14;               // 0x14
    Tuple *prev;                     // 0x18
    char pad2[0x14];
    tagSYM *reg;                     // 0x28
    int field_2c;                    // 0x2c
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
Tuple *__fastcall PpSsaSimpleHigh32BitsZero(Tuple *t, Tuple *other);
int __fastcall PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *wl, Tuple *t);
int __fastcall PpSsaWLAllVisited(tagPPSSAWORKLIST *wl);
void __fastcall PpSsaExtendMov(Tuple *t);

// @ 0x10081a60 open layout: the profiled build moves the exit and the second worklist into cold blocks at 0x102cee65; ours keeps the loops in line
int __fastcall PpSsaHigh32BitsZero(Tuple *t, int flag, int *out)
{
    if (out)
        *out = 0;
    Tuple *def = PpSsaFindDef(t, (Tuple **)out);
    if (!def)
        return 0;
    if (def->opcode == 0x529) {
        tagPPSSAWORKLIST wl;
        wl.count = 0;
        PpSsaWLAddToUnvisitedNoDup(&wl, def);
        while (!PpSsaWLAllVisited(&wl)) {
            Tuple *cur = wl.items[wl.count++];
            Tuple *src = cur->src;
            if (!src)
                continue;
            Tuple *sdef = PpSsaFindDef(src, (Tuple **)out);
            if (!sdef)
                return 0;
            if (sdef->opcode == 0x529) {
                if (!PpSsaWLAddToUnvisitedNoDup(&wl, sdef))
                    return 0;
                src = src->next;
                if (!src)
                    continue;
            }
            Tuple *simple = PpSsaSimpleHigh32BitsZero(src, 0);
            if (!simple)
                return 0;
            if (simple->opcode == 0x13b) {
                tagPPSSAWORKLIST wl2;
                wl2.count = 0;
                while (!PpSsaWLAllVisited(&wl2)) {
                    Tuple *item = wl2.items[wl2.count++];
                    PpSsaExtendMov(item);
                }
            }
        }
    } else {
        Tuple *simple = PpSsaSimpleHigh32BitsZero(t, 0);
        if (!simple)
            return 0;
    }
    if (out)
        *out = 1;
    if (!flag)
        return 1;
    return 0;
}

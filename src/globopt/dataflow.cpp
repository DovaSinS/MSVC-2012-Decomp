// Updating the data-flow information of a loop before it is optimised.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;

extern int GoptLoopOptimizeThreshold;

struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *first;
    tagBLOCK *last;
    char pad_1c[0x2c];
    unsigned char flags_4c;
};

void GoptBuildConservativeReaching(tagLOOP *loop);
void GoptCheckLoop(tagLOOP *loop);
void GdfAvailableExpressions(tagBLOCK *first, tagBLOCK *last);
void *BvAllocPbv(int words);
void SbvNextEx(void *bv, void *it, void *result);
tagSYM *SymKeyToSym(int key);
unsigned char IsOpcodeAssertion(unsigned long op);
unsigned char SbvTestBit(void *bv, int bit);
void SbvSetBit(void *bv, int bit);
void SbvOr(void *dst, void *src);
void SbvFree(void *bv);
void SbvCopy(void *dst, void *src);

// @ 0x10156380 open other: the original carries the small-loop flag and the two block pointers in registers and tail-merges the two data-flow calls; this build uses a larger frame and reloads them
void __fastcall GoptUpdateDataFlow(tagLOOP *loop, tagFUNC *fn)
{
    tagBLOCK *last = loop->last;
    tagBLOCK *first = loop->first;
    int size = *(int *)((char *)last + 0xb4) - *(int *)((char *)first + 0xb4) + 1;
    char small = size <= GoptLoopOptimizeThreshold;

    if (tls[0xde50]) {
        GoptBuildConservativeReaching(loop);
        GoptCheckLoop(loop);
        if (!(loop->flags_4c & 1) && small) {
            GdfAvailableExpressions(first, last);
            return;
        }
    }

    void *bv = BvAllocPbv(8);
    *(unsigned char *)((char *)bv + 4) = 8;
    char iter[0x20];
    (void)iter;
    int key = (int)SymKeyToSym(*(int *)((char *)first + 4));
    for (;;) {
        key = (int)SymKeyToSym(key);
        tagSYM *sym = (tagSYM *)(size_t)key;
        Tuple *instr = sym ? (Tuple *)sym->field_1c : 0;
        if (!instr)
            break;
        if (instr->opcode != 0x510 && IsOpcodeAssertion(instr->opcode)) {
            int ok = 1;
            Tuple *s = instr->next;
            while (s) {
                unsigned char k = s->kind;
                if (k <= 2) {
                    if (!SbvTestBit(bv, (int)(long)s->sym))
                        ok = 0;
                } else if (k == 3 || (k > 5 && k < 8) || k > 8) {
                    /* not a tracked symbol */
                } else {
                    SbvOr(bv, (void *)((char *)s->sym + 0x54));
                }
                s = s->next;
            }
            if (ok)
                SbvSetBit(bv, (int)(long)sym);
        }
        instr = instr->next;
        if (!instr)
            break;
    }
    SbvFree(bv);
    GdfAvailableExpressions(first, last);
}

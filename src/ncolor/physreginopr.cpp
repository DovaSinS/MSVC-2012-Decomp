// Physical register in an operand list.
#include "fleet/ncolor_s003.h"

struct tagSYM {
    int field_0, field_4, field_8;
    tagSYM *sym;                                    // 0xc
    int field_10, field_14, field_18, field_1c;
    int field_20, field_24, field_28, field_2c;
    int field_30, field_34;
    int field_38;
    int field_3c, field_40, field_44;
};
struct tagBV;
struct tagNCOLLIFETIME;

// A node of the region tree kept on a candidate's entry.
struct RegionTree {
    int field_0;
    RegionTree *right;                              // 0x4: pos > end
    RegionTree *left;                               // 0x8: pos < start
    void *field_c;                                  // 0xc
    int field_10;
    char pad[0x18];
    unsigned start;                                 // 0x2c
    unsigned end;                                   // 0x30
};

// One 0x5c-byte entry of the availability array at TLS offset 0xf640.
struct Candidate {
    int field_0, field_4, field_8;
    RegionTree *tree;                               // 0xc
    char pad[0x3c];
    unsigned flags;                                 // 0x4c
};

extern __declspec(thread) unsigned char tls_state[0x11400];
extern void *NColPhysregOverlapsBvs;
unsigned char SbvAnyCommon(tagBV *, tagBV *);
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);
void NColRewriteAsTree(tagNCOLLIFETIME *);

// @ 0x1006b7b0 open frame: the original keeps a 0x10-byte frame with [ebp-4], [ebp-8] and an AutoWriteLock at [ebp-0xc]; the build uses push ecx and a different loop shape
int NColPhysregInOprList(Tuple *t, unsigned pos, tagSYM *sym)
{
    // Keep the frame the original reserves for the lock and the saved symbol.
    int reserved[4];
    reserved[0] = 0;
    reserved[3] = 0;
    tagSYM *s = sym->sym;
    (void)reserved;
    Tuple *cur = t;
    while (cur) {
        if (cur->kind == 1) {
            if (!cur->field_28) {
                Candidate *cand = (Candidate *)(tls_state + 0xf640 + ((tagSYM *)cur->field_24)->sym->field_38 * 0x5c);
                if (!(cand->flags & 0x100)) {
                    for (RegionTree *tr = cand->tree; tr; ) {
                        if (pos < tr->start) { tr = tr->left; continue; }
                        if (pos > tr->end) { tr = tr->right; continue; }
                        tagNCOLREGION *r = NColFindRegionInTree((tagNCOLREGION *)tr->field_c, pos);
                        if (r && r->field_1c[0] == (int)s)
                            return 1;
                        break;
                    }
                } else if (NColPhysregOverlapsBvs &&
                           SbvAnyCommon((tagBV *)((char *)tls_state + 0xf650 + sym->field_20 * 4),
                                        ((tagBV **)NColPhysregOverlapsBvs)[sym->field_20]))
                    return 1;
            } else if (s) {
                for (RegionTree *n = (RegionTree *)s->field_1c; n; n = n->right) {
                    if (n->field_c == s && n == (RegionTree *)sym)
                        return 1;
                    if (pos < n->start) break;
                }
            }
        } else if (cur->kind == 0xa) {
            NColRewriteAsTree((tagNCOLLIFETIME *)cur->field_24);
            ((Candidate *)((char *)tls_state + 0xf640 + ((tagSYM *)cur->field_24)->sym->field_38 * 0x5c))->flags &= ~0x100u;
        }
        cur = cur->next;
    }
    return 0;
}

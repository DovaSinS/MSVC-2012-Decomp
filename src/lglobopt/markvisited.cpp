// Marking the tree of tuples that feed a tuple as visited.
#include "tuple.h"

extern const unsigned long RegAttrib[];            // ?RegAttrib@@3QBKB
extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned char *tls_ed0c;

struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;                           // +8
    char pad_9[0x20 - 9];
    int reg;                                       // +0x20, an index into RegAttrib
};
struct TagSYMList { TagSYMList *next; Tuple *tup; };
struct tagTUPLIST;

void __fastcall LgoMarkTreeRecurseSrc(Tuple *, Tuple *, tagTUPLIST **);
int __fastcall VtIsUseCountZero(unsigned);
int __fastcall LgoCanDeleteTup(Tuple *);
TagSYMList *__fastcall MscListNew(int, TagSYMList **);

// @ 0x101a7e70 open other: the original aligns the stack to eight bytes and keeps the whole visit walk in one loop with the kind masks tested in separate cold blocks; this compiler spills the list pointer and splits the loop into two paths
void __fastcall LgoMarkTreeVisited(Tuple *t, tagTUPLIST **list)
{
    if (t->field_24)
        return;
    t->field_24 = 1;
    Tuple *src = t->src;
    while (src) {
        unsigned char kind = src->kind;
        unsigned one = 1;
        bool skip = false;
        if (((one << kind) & 6) != 0) {
            if (kind != 1)
                skip = true;
            else {
                SrcInfo *info = (SrcInfo *)src->field_28;
                if (!info || info->byte8 != kind || (RegAttrib[info->reg] & 4))
                    skip = true;
                if ((src->field_14 & 3) != 0)
                    skip = true;
            }
        } else if (((one << kind) & 0x60) == 0) {
            skip = true;
        }
        if (!skip) {
            LgoMarkTreeRecurseSrc(t, src, list);
            if (list && VtIsUseCountZero((unsigned)src->field_14 >> 2))
                break;
            if (src->prev) {
                Tuple *def = src->prev;
                if (((one << def->kind) & 6) != 0 && def->kind == 1) {
                    SrcInfo *info = (SrcInfo *)def->field_28;
                    if (info && !(RegAttrib[info->reg] & 4) && LgoCanDeleteTup(def)) {
                        TagSYMList *node = MscListNew(8, (TagSYMList **)((char *)tls_ed0c + 0xed2c));
                        (void)list;
                        node->tup = def;
                        node->next = (TagSYMList *)*list;
                        *list = (tagTUPLIST *)node;
                    }
                }
            }
        }
        src = src->next;
    }
}

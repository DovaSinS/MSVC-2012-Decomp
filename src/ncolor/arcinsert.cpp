// Finding the point at which an arc load has to be inserted.
#include "fleet/tuple_s003.h"

extern __declspec(thread) void *tls_f64c;

struct tagNCOLLOAD { char pad[0xc]; unsigned from; unsigned to; };
struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct Arc { char pad[0xc]; Arc *next; };
struct Block {
    char pad[8];
    Arc *arc;
    char pad2[0xa4];
    int field_b4;
    int field_b8;
    Arc *succ;
};

extern "C" {
    Tuple *__fastcall sub_1019dbb0(tagBLOCK *);                                             // NColGetBlockLoadPosition
    char __fastcall sub_1019dbe0(tagSYM *, tagBLOCK *);                                     // NColMdRequiresSingleSuccAirlock
    tagBLOCK *__fastcall sub_100471f0(tagFUNC *, Arc *, tagBLOCK *, tagBLOCK *);            // FgInsertAirlockBlock
    Tuple *__fastcall sub_10222200(tagBLOCK *);                                             // NColGetBlockLoadPositionStart
}

// @ 0x1019db00 open layout: the original tests the single-successor airlock case first and keeps the rare "no arc" path in a cold block at 0x102d0570; this compiler falls through into that path and keeps the candidate blocks in different registers.
Tuple *__fastcall NColGetArcInsertPoint(tagNCOLLOAD *load, tagFUNC *func, tagBLOCK **out, tagSYM *sym)
{
    void **arr = (void **)tls_f64c;
    tagBLOCK *from = (tagBLOCK *)arr[load->from];
    tagBLOCK *to = (tagBLOCK *)arr[load->to];
    Arc *arc = ((Block *)from)->succ;

    if (!arc || *(void **)arc) {
        Block *tb = (Block *)to;
        if (!tb->arc)
            return sub_10222200(to);
        if (!tb->arc->next) {
            *out = to;
            return sub_10222200(to);
        }
        if (!arc)
            return 0;
        Arc *s = (Arc *)((char *)arc + 0xc);
        if (s != tb->arc) {
            while (s) {
                Block *sb = (Block *)((char *)s - 0xc);
                if (sb->field_b8 < 0 && ((Block *)sb->succ)->succ == tb->arc) {
                    to = (tagBLOCK *)sub_100471f0(func, s, to, from);
                    *out = to;
                    return sub_1019dbb0(to);
                }
                s = s->next;
                if (!s)
                    return 0;
            }
            return 0;
        }
        to = (tagBLOCK *)sub_100471f0(func, arc, to, from);
        *out = to;
        return sub_1019dbb0(to);
    }

    if (sub_1019dbe0(sym, from))
        return 0;
    *out = from;
    return sub_1019dbb0(from);
}

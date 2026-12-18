// Recognition of ordinary calls and segment crossings in the inline candidate.
#include "fleet/tuple_s012.h"

struct tagSYMBOL;

struct CallTls {
    char pad[0x123f4];
    int flag;
};
extern __declspec(thread) CallTls tls_123f4;
extern int __fastcall WarnForFailedInline(Tuple *t, Tuple *child);
extern char *__fastcall extract_base_text_segm(void *sym);
extern int __stdcall strncmp(const char *a, const char *b, unsigned n);
extern char *__fastcall strchr(const char *s, int c);
extern unsigned __stdcall strcpy_s(char *dst, unsigned n, const char *src);
extern const char *g_10016944;

// @ 0x100bc2a0 open layout: whole body present; the two probes of the candidate list and the warning path sit in cold blocks in the original
int __fastcall InlIsNormalCall(Tuple *t)
{
    Tuple *s = t->src;
    CallTls *p = &tls_123f4;
    int special = p->flag != 0;
    if (!special && s->kind == 4) {
        Tuple *x = (Tuple *)s->field_24;
        if (*(unsigned char *)((char *)x + 0x34) == 4 &&
            (*(unsigned *)((char *)x + 0x3b) & 0x8000))
            return 1;
    }
    if (s->kind != 2 && !special)
        return 0;
    Tuple *y = (Tuple *)((Tuple *)s->field_24)->field_24;
    y = y ? *(Tuple **)((char *)y + 4) : 0;
    if (y && *(unsigned char *)((char *)y + 0x34) == 4 &&
        (*(unsigned *)((char *)y + 0x3b) & 0x8000) &&
        !(*(unsigned *)((char *)y + 0x3b) & 0x400)) {
        for (Tuple *z = s; z; z = z->next) {
            if (((1u << z->kind) & 6) == 0)
                continue;
            Tuple *e = (Tuple *)z->field_24;
            if (!e || !*(void **)((char *)e + 0x18))
                continue;
            Tuple *k = *(Tuple **)((char *)e + 0x18);
            if (k->kind == 0x12 && *(unsigned short *)((char *)k + 0x48) == 0xbb5)
                return 1;
        }
    }
    if (s->kind == 4 && *(unsigned char *)((char *)((Tuple *)s->field_24) + 0x34) == 4 &&
        !(*(unsigned *)((char *)((Tuple *)s->field_24) + 0x3b) & 0x8000) &&
        (*(unsigned *)((char *)((Tuple *)s->field_24) + 0x3b) & 0x80000))
        WarnForFailedInline(t, s);
    return 0;
}

// @ 0x100bc4c0 open layout: whole body present; the long string-comparison path is in the original's cold area
int __fastcall InlBadSegmentCrossing(tagSYMBOL *a, tagSYMBOL *b)
{
    if (*(unsigned *)((char *)a + 0x5c) & 0x2080)
        return 0;
    char *sa = *(unsigned char *)((char *)a + 0x20) & 0x20 ? extract_base_text_segm(a) : *(char **)((char *)a + 0xc);
    char *sb = *(unsigned char *)((char *)b + 0x20) & 0x20 ? extract_base_text_segm(b) : *(char **)((char *)b + 0xc);
    sa = *(char **)(sa + 4);
    sb = *(char **)(sb + 4);
    if (strncmp(sa, g_10016944, 4) == 0 && strncmp(sb, g_10016944, 4) == 0) {
        char na[0x1020], nb[0x1020];
        strcpy_s(na, 0x101e, sa);
        strcpy_s(nb, 0x101e, sb);
        char *da = strchr(na, '$');
        char *db = strchr(nb, '$');
        if (da) *da = 0;
        if (db) *db = 0;
        int d = 0;
        const char *x = na, *y = nb;
        while (*x && *x == *y) { ++x; ++y; }
        d = (unsigned char)*x - (unsigned char)*y;
        return d != 0;
    }
    return strncmp(sb, g_10016944, 4) != 0;
}

// @ 0x100bc550 open regalloc: whole body present; the build keeps the two list walkers in opposite registers
int __fastcall UsesMBArg(Tuple *t)
{
    Tuple *s = t->src;
    if (!s)
        return 0;
    unsigned one = 1;
    unsigned char k = s->kind;
    if (((one << k) & 6) == 0)
        return 0;
    Tuple *x = (Tuple *)s->field_24;
    if (!*(void **)((char *)x + 0x18))
        return 0;
    Tuple *e = *(Tuple **)((char *)x + 0x18);
    if (e->opcode != 0x50d)
        return 0;
    Tuple *a = (Tuple *)e->field_24;
    if (((one << a->kind) & 6) && *(void **)((char *)((Tuple *)a->field_24) + 0x18)) {
        Tuple *c = *(Tuple **)((char *)((Tuple *)a->field_24) + 0x18);
        if (c->kind == 0x12 && *(unsigned short *)((char *)c + 0x48) == 0xbb5)
            return 1;
    }
    if (((one << a->kind) & 6) && *(void **)((char *)((Tuple *)a->field_24) + 0x18))
        return 1;
    return UsesMBArg(a) | UsesMBArg(e->src);
}

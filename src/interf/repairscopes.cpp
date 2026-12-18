// Repairing the scope markers around a function's entry.
#include "internal.h"

extern __declspec(thread) void *tls_11534;
extern __declspec(thread) int tls_ece8;

struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncPart {
    char pad_0[0x20];
    Tuple *field_20;
};
struct FuncSlots {
    FuncRec *rec;
    FuncPart *part;
};
struct tagFUNC {
    char pad_0[8];
    FuncSlots *field_8;
};

struct ScopeRec {
    void *next;
    char *end;
};

Tuple *__fastcall ItfRepairOneScope(Tuple *a, Tuple *b);

// @ 0x10099610 open layout: the original walks a nested scope-record array first (clearing field_0x38 for every entry whose +8 byte is not 0x10), then clears tls_ece8 and inserts the two pragmas; the profile places that array walk on a separate cold path reached only when the scope list is non-empty. Here the two phases are in one fall-through body and the pragma-insertion block order differs.
void __fastcall ItfRepairScopes(tagFUNC *func)
{
    char *holder = (char *)tls_11534;
    ScopeRec *s = *(ScopeRec **)(holder + 0x10);
    for (; s; s = (ScopeRec *)s->next) {
        char *p = (char *)s + 0xc;
        char *end = s->end;
        while (p < end) {
            if (*(unsigned char *)(p + 8) != 0x10)
                *(int *)(p + 0x38) = 0;
            p += 0x64;
        }
    }
    tls_ece8 = 0;
    FuncSlots *slots = func->field_8;
    Tuple *entry = Tuple::FindNext(slots->rec->first, 0x17);
    Tuple *a = Tuple::MakePragma(0x598);
    Tuple::InsertAfter(entry, a);
    Tuple *b = Tuple::MakePragma(0x599);
    Tuple::InsertBefore(slots->part->field_20, b);
    ItfRepairOneScope(a, a);
    if (!a->field_28) {
        Tuple::Remove(a, 0);
        Tuple::Remove(b, 0);
    }
}

// Removing the uses of a dummy component from a definition.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) char *tls_f640;

struct Component { char pad[0x38]; unsigned id; };

extern "C" {
    void __fastcall sub_10098b30(Tuple *, Tuple *);                    // Tuple::RemoveSrc
    void __fastcall sub_1009adf0(void **, unsigned);                   // NColRemoveFromTupList
    void __fastcall sub_100c66e0(void *, unsigned);                    // NColRemoveRegionUse
}

static unsigned componentId(Tuple *t)
{
    Component *c = *(Component **)((char *)t + 0x24);
    Component *inner = *(Component **)((char *)c + 0xc);
    return inner->id;
}

// @ 0x100ca640 open regalloc: the original walks the source chain with the candidate in ecx and the matching tuple in edx, then falls into a shared removal path; this compiler keeps these in different registers and splits the blocks differently under the profile.
void __fastcall NColRemoveDummyComponentUses(Tuple *def, Tuple *t, unsigned flag)
{
    if (def->opcode == 0x577)
        return;
    Tuple *s = t->src;
    while (s && s->kind != 1)
        s = s->next;
    if (!s)
        return;
    unsigned id = componentId(s);

    Tuple *match = 0;
    for (Tuple *c = def->src; c; ) {
        if (c->kind != 1) {
            sub_10098b30(def, 0);
            break;
        }
        if (componentId(c) == id) {
            if (!(*(unsigned char *)((char *)c + 0x1c) & 0x80))
                match = c;
            sub_10098b30(def, match);
            break;
        }
        c = c->next;
    }

    if (!flag)
        return;
    char *entry = tls_f640 + id * 0x5c;
    sub_1009adf0((void **)(entry + 0x18), 0);
    sub_1009adf0((void **)(entry + 0x1c), 0);
    if (*(unsigned *)(entry + 8))
        sub_100c66e0(entry, 0);
}

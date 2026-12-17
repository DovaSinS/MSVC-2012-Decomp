// Managed-object field layout helpers.
#include "internal.h"

struct tagMOD;
struct tagCILMETASCOPE;
int ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c);
int IMetaIsSafeLayout(tagCILMETASCOPE *cls, unsigned field);
void ItfManagedAddObjectFieldOffset(int field, int offset);
extern __declspec(thread) int tls_index;
struct ManagedOffset;
extern __declspec(thread) char tls_ecec[];

struct ManagedOffset {
    ManagedOffset *next;
    int field_4;
    int field_8;
    int field_c;
};

// @ 0x101ccb30 open frame: the original reserves a 16-byte frame; the build drops the unused fourth slot
void ItfManagedStoreObjectFieldOffset(Tuple *t)
{
    int field, clsbase, offset, extra;
    (void)extra;
    if (!ItfManagedParseObjectField(t, &field, &clsbase, (tagMOD **)&offset))
        return;
    if (!IMetaIsSafeLayout((tagCILMETASCOPE *)(clsbase + 0x2f4), field))
        return;
    ItfManagedAddObjectFieldOffset(field, offset);
}

// @ 0x101ccad0 open other: the TLS head at offset 0xebec is emitted here as an absolute 0; the mangled parse call differs
long ItfManagedGetObjectFieldOffset(Tuple *t)
{
    int a, b, c;
    tagMOD *mod = 0;
    if (!ItfManagedParseObjectField(t, &c, &b, &mod))
        return -1;
    a = (int)mod;
    ManagedOffset *list = *(ManagedOffset **)(tls_ecec - 0x100);
    if (!list)
        return -1;
    for (ManagedOffset *p = list; p; p = p->next) {
        if (p->field_8 == b && p->field_4 == c)
            return p->field_c;
    }
    return -1;
}

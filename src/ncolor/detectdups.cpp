// Detecting duplicate spills and renaming the candidates when it is safe.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern "C" int FWvmSafe;

extern __declspec(thread) char *tls_dcf4;
extern __declspec(thread) void *tls_11534;
extern __declspec(thread) unsigned tls_f6c8;
extern __declspec(thread) void *tls_f6cc;

struct tagFUNC;

void __fastcall NColDdsDetermineCandidatePairs(tagFUNC *);
void __fastcall NColDdsCalcGenKill(tagFUNC *);
void __fastcall NColDdsPropagateLiveness(tagFUNC *);
void __fastcall NColDdsVerifyLegalRenames(tagFUNC *);
int __fastcall NColDdsRemaining(void);
void __fastcall NColDdsRenameCandidates(tagFUNC *);

struct Node {
    Node *next;                                         // 0
    char pad[4];
    char *begin;                                        // 8
    char *end;                                          // c
    char pad2[0x2c];
    unsigned field_38;
    unsigned field_3c;
    unsigned field_40;
    unsigned field_44;
};

// @ 0x1017a7c0 open regalloc: the original holds the tls block in ebx, the function argument in edi and the list walk in ecx, then tail-calls the rename helper from a cold block; this compiler uses different registers and a plain call and lays the profile-selected cold blocks out inline.
void __fastcall NColDetectDuplicateSpills(tagFUNC *func)
{
    if (!tls_dcf4)
        return;
    if (FWvmSafe)
        return;

    for (Node *n = *(Node **)((char *)tls_11534 + 0x10); n; ) {
        Node *p = n->next;
        if (p) {
            char *cur = p->begin;
            if (cur >= p->end)
                ;
            else if (*(unsigned char *)(cur + 8) != 0x10)
                cur += 0x64;
            p->field_38 = 0;
            p->field_3c = 0;
            p->field_40 = 1;
            p->field_44 = 0;
        }
        n = p;
    }

    char *list = (char *)&tls_f6c8 - 4;                 // tls_f6bc
    *(void **)list = 0;
    tls_f6c8 = 0;
    tls_f6cc = list;
    NColDdsDetermineCandidatePairs(func);
    if (tls_f6cc != list) {
        NColDdsCalcGenKill(func);
        NColDdsPropagateLiveness(func);
        NColDdsVerifyLegalRenames(func);
        if (NColDdsRemaining())
            NColDdsRenameCandidates(func);
    }
}

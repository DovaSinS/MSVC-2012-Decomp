// Removing back-edge symbols from an inlinee's scope list.
#include "fleet/tuple_s012.h"

struct tagFUNC {
    char pad_0[8];
    void *list;
    char pad_c[0xdccc - 0xc];
};

struct TlsScope {
    char pad_dccc[0xdccc];
    void *current;
};
extern __declspec(thread) TlsScope tls_dccc;

extern int __fastcall SymIsEHCondVar(Tuple *t);
extern void __fastcall SymFree(Tuple *t);
extern void __fastcall Free(void *p);

// @ 0x1018e810 open layout: the profiled cold blocks and the TLS current-scope swap do not match byte-exactly
void __fastcall RemoveBESyms(tagFUNC *f, int flag)
{
    Tuple *head = *(Tuple **)(*(void **)((char *)f + 8));
    head = *(Tuple **)((char *)head + 0x1c);
    while (head) {
        Tuple *next = head->next;
        if (head->flags & 1) {
            Tuple *p = *(Tuple **)((char *)head + 0x34);
            while (p) {
                if (((1u << (p->kind & 0x1f)) & 6) != 0) {
                    Tuple *instr = *(Tuple **)((char *)p + 0x24);
                    if (instr->kind == 3 && !SymIsEHCondVar(instr)) {
                        Tuple *sym = *(Tuple **)((char *)instr + 0xc);
                        if (*(int *)((char *)sym + 0x44) == flag)
                            SymFree(instr);
                    }
                }
                p = p->next;
            }
            p = *(Tuple **)((char *)head + 0x30);
            while (p) {
                if (((1u << (p->kind & 0x1f)) & 0xc) == 0)
                    break;
                p = p->next;
            }
        }
        if (head->kind == 0x1a)
            break;
        void *save = tls_dccc.current;
        tls_dccc.current = f;
        Free(head);
        tls_dccc.current = save;
        head = next;
    }
}

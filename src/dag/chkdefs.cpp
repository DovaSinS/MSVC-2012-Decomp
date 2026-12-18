// Checking definitions of a symbol against interfering nodes.
struct tagSYM {
    int field_0;                         // 0
    char fill_4[8];                      // 4 .. 0xb
    int field_c;                         // 0xc
};
struct tagDAGNODE;
struct tagDAGEDGE {
    char fill_0[0x14];                   // 0 .. 0x13
    unsigned short field_14;             // 0x14
};
struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};
class Tuple {
public:
    char fill_0[0xc];                    // 0 .. 0xb
    unsigned char kind;                  // 0xc
};

struct TlsBlock {
    char pad[0xda60];
    tagDAGSYMLIST *da60;
};
struct TlsSymbols {
    char pad[0x113f4];
    unsigned char *base;
};
extern __declspec(thread) TlsBlock tls_block;
extern __declspec(thread) TlsSymbols tls_syms;
extern int g_103e706c;
extern int g_103e7070;

int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b);
void *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);
void __fastcall SchmdAdjustRegOutputDepStall(tagSYM *sym, tagDAGEDGE *edge);
void __fastcall SchmdAdjustRegTrueDepStall(tagDAGEDGE *edge, tagSYM *sym, tagSYM *sym2);

// @ 0x100e5020 open other: register allocation and block order differ; the original keeps the first argument in ebx, saves ebx in its prologue and inlines the mode==1 tail, while ours keeps it in edi.
void __fastcall DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    for (tagDAGSYMLIST *e = tls_block.da60; e; e = e->next) {
        if (!ItfSymsPartialInterf(e->sym, sym))
            continue;

        if (mode == 1) {
            tagDAGEDGE *edge = (tagDAGEDGE *)DagMakeOrUpdateDep(e->node, node, 1);
            SchmdAdjustRegTrueDepStall(edge, sym, sym);
        } else if (mode == 4) {
            tagDAGEDGE *edge = (tagDAGEDGE *)DagMakeOrUpdateDep(e->node, node, 4);
            SchmdAdjustRegOutputDepStall((tagSYM *)e->node, edge);
            if (sym->field_c == (int)(tls_syms.base + 0x89e4))
                continue;
        } else if (mode == 0x20) {
            tagDAGEDGE *edge = (tagDAGEDGE *)DagMakeOrUpdateDep(e->node, node, 0x20);
            edge->field_14 = 1;
        } else {
            DagMakeOrUpdateDep(e->node, node, mode);
        }

        if (sym->field_0 == g_103e706c || sym->field_0 == g_103e7070) {
            if (tuple->kind == 0x11 || tuple->kind == 0xf)
                return;
        }
        if (ItfSymsTotalInterf(e->sym, sym))
            return;
    }
}

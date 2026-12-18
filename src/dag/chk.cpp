// Checking the references and definitions recorded for a symbol.
struct tagSYM;
struct tagDAGNODE;

struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};

class Tuple;

struct TlsBlock {
    char pad[0xda58];
    tagDAGSYMLIST *da58;
};
extern __declspec(thread) TlsBlock tls_block;

int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
void *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);

// Interfere every node that references `sym` with `node`.
// @ 0x100e4e80 open regalloc: the original pushes ecx in its prologue and tests the list at the top of the loop; ours rotates the loop and has a different epilogue.
void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    tagDAGSYMLIST *e = tls_block.da58;
    while (e) {
        if (ItfSymsPartialInterf(e->sym, sym)) {
            DagMakeOrUpdateDep(e->node, node, mode);
            return;
        }
        e = e->next;
    }
}

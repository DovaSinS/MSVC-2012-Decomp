// Volatile dependence edges in the scheduler's DAG.
struct tagDAGNODE;

struct TlsBlock {
    char pad[0xda40];
    tagDAGNODE *da40;
};
extern __declspec(thread) TlsBlock tls_block;
void *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagMakeVolatileDep(tagDAGNODE *node);

// @ 0x100e5400 open regalloc: the original saves ecx and edi around its call and loads the TLS value into ecx before the test; ours saves only esi.
void __fastcall DagMakeVolatileDep(tagDAGNODE *node)
{
    tagDAGNODE *last = tls_block.da40;
    if (last) {
        DagMakeOrUpdateDep(last, node, 0x2000);
    } else {
        tls_block.da40 = node;
    }
}

// Rebuilding the flow graph and re-recognising loops.
#include "tuple.h"

struct tagFUNC { char pad_0[8]; void *field_8; };
struct FuncInner { Tuple *field_1c; };

enum tagMEMPOOL { MPOOL_9 = 9 };
void __fastcall freemem(tagMEMPOOL);
void __fastcall FgBuildFlowGraph(tagFUNC *fn);
void __fastcall FgLoopRecog(tagFUNC *fn, unsigned char);
void __fastcall PogoFgAnnotateFlowGraph(tagFUNC *fn);
void __fastcall HshEnterAssign(Tuple *t, unsigned char);
void __fastcall HshCompareAssertion(Tuple *t);

extern __declspec(thread) unsigned char tls_0[0x10800];

// @ 0x10164e90 open layout: the original moves the two pogo flag updates into cold blocks; the build keeps them inline
void __fastcall GoptRebuildFlowGraph(tagFUNC *fn, unsigned char b)
{
    freemem(MPOOL_9);
    if (*(int *)&tls_0[0x1073c] == 2)
        *(int *)&tls_0[0x1074c] = 1;
    FgBuildFlowGraph(fn);
    FgLoopRecog(fn, 0);
    if (*(int *)&tls_0[0x1073c] == 2) {
        *(int *)&tls_0[0x1074c] = 0;
        PogoFgAnnotateFlowGraph(fn);
    }
    if (b) {
        FuncInner *inner = *(FuncInner **)fn->field_8;
        Tuple *t = inner->field_1c;
        if (!t) {
            HshEnterAssign(0, 0);
        } else {
            while (t->opcode != 0x510 && t->opcode != 0x53d)
                t = t->next;
            if (t->opcode == 0x510)
                HshEnterAssign(t, 1);
            else
                HshCompareAssertion(t);
        }
    } else {
        tls_0[0xde50] = 0;
    }
}

// Interprocedural restrict analysis: bottom-up propagation and summaries.
#include "ip-restrict.h"

extern int PogoMasterFlag;
extern void *CallGraphInstance;
extern int NoCodeGenPass;
extern int SymExtractOpcode[];

bool __fastcall WpaEntryIsTrackable(void *entry);
void *__fastcall SSGetBESym(void *sym);
bool __fastcall WpaSymCanBeRestrict(void *sym);
void __fastcall WpaSetSymNoRestrict(void *sym, int phase);
void *__fastcall FindNext(void *list, unsigned char kind);
void __fastcall ChangeAddrSrcToSymSrc(void *sym);
void __fastcall WpaBUProcessDefinitions(tagFUNC *func, void *sym, int a);
void __fastcall WpaBUProcessUses(tagFUNC *func, void *sym, int a);
void __fastcall WpaBUAddParameterRestrictnessDependencies(tagFUNC *func);
void __fastcall WpaBUCollectRestrictParams(void *sym);
void __fastcall WpaBUTryMakeFuncRestrict(tagFUNC *func);
void __fastcall WpaBUCollectAlmostRestrictParams(tagFUNC *func);
int __fastcall MakeDataAddr(unsigned int opcode);
void __fastcall ReplaceSrc(void *sym, void *data, int a);

// @ 0x101cd6c0 open frame: the original reserves a 0x20-byte frame for the two edge iterators; the build keeps iterators in registers
bool InterProceduralRestrictAnalysis::RestrictSolver::PropagateToCaller(
    tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool a, bool b)
{
    restricted = 0;
    if (!node || !a)
        return false;
    void **list = (void **)node;
    for (void *it = list[5]; it != list[6]; it = (void *)((char *)it + 4)) {
        if (UpdateRestrictness((tagCALLGRAPHNODE *)it))
            restricted = 1;
    }
    if (!restricted)
        return false;
    AppendToBottomUpWorkList(field_8, node);
    EdgeIterator i = beginRealCalleeEdge(node);
    EdgeIterator e = endRealCalleeEdge(node);
    for (; i != e; ++i) {
        tagCALLGRAPHNODE *callee = (tagCALLGRAPHNODE *)i.current->field_c;
        if (IsValidNode(CallGraphInstance, callee))
            AppendToBottomUpWorkList(field_8, callee);
    }
    return restricted != 0;
}

// @ 0x101cd7a0 open frame: the original tests PogoMasterFlag before setting up a frame; the build establishes a frame pointer first
void __fastcall InterProceduralRestrictAnalysis::SummarizeFunction(tagFUNC *func)
{
    if (PogoMasterFlag == 1)
        return;
    if (WpaEntryIsTrackable(*(void **)func))
        return;
    void *be = SSGetBESym(*(void **)((char *)func + 4));
    if (be && WpaSymCanBeRestrict(be))
        WpaSetSymNoRestrict(be, 0);
    void *p = FindNext(*(void **)((char *)func + 8), 0x17);
    (void)p;
    for (; p; p = *(void **)((char *)p + 4)) {
        void *s = *(void **)((char *)p + 0x24);
        if (s && WpaSymCanBeRestrict(s))
            WpaSetSymNoRestrict(s, 0);
    }
    p = *(void **)((char *)func + 8);
    for (p = *(void **)((char *)p + 0x1c); p; p = *(void **)((char *)p + 4)) {
        if (*(unsigned char *)((char *)p + 0xd) & 1) {
            ChangeAddrSrcToSymSrc(p);
            WpaBUProcessDefinitions(func, p, 0);
            WpaBUProcessUses(func, p, 0);
        }
    }
    WpaBUAddParameterRestrictnessDependencies(func);
    p = *(void **)((char *)func + 8);
    for (p = *(void **)((char *)p + 0x1c); p; p = *(void **)((char *)p + 4)) {
        if ((*(unsigned char *)((char *)p + 0xd) & 1) &&
            *(unsigned char *)((char *)p + 0xc) == 0xe)
            WpaBUCollectRestrictParams(p);
    }
    WpaBUTryMakeFuncRestrict(func);
    WpaBUCollectAlmostRestrictParams(func);
    if (NoCodeGenPass == 0) {
        p = *(void **)((char *)func + 8);
        for (p = *(void **)((char *)p + 0x1c); p; p = *(void **)((char *)p + 4)) {
            void *s = *(void **)((char *)p + 0x30);
            if (s && *(unsigned char *)((char *)s + 0xc) == 2) {
                void *d = *(void **)((char *)s + 0x24);
                if (d && *(int *)((char *)d + 4)) {
                    void *data = (void *)MakeDataAddr(SymExtractOpcode[*(unsigned char *)((char *)d + 8)]);
                    ReplaceSrc(p, data, 0);
                }
            }
        }
    }
}

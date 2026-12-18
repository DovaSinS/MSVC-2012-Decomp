struct tagCGNLIST {
    int fields[3];
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xf8];
    unsigned field_fc_0 : 2;
    unsigned sccState : 2;
    unsigned field_fc_4 : 28;
};
extern int g_103e5f50;
extern void *g_103e5f38;
extern tagCALLGRAPHNODE *g_103e5f30;
void CgNodeStackInit(tagCGNLIST *stack, unsigned long size);
void CgIdentifySccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack);

// Finds the groups of functions that call each other, from every node not visited yet.
// @ 0x1013ade0 forced 0,4,1,2,3,5
void CgIdentifyStronglyConnectedComponents()
{
    tagCGNLIST stack;
    g_103e5f50 = 0;
    g_103e5f38 = 0;
    CgNodeStackInit(&stack, 16);
    for (tagCALLGRAPHNODE *n = g_103e5f30; n; n = n->next)
        if (!n->sccState)
            CgIdentifySccNode(n, &stack);
}

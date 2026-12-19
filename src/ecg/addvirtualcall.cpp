struct tagCALLGRAPHNODE;
struct tagSYMBOL;
struct VirtualCall {
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
    unsigned short site;
    VirtualCall *next;
};
struct tagRICHTYPE {
    char field_0[0x24];
    VirtualCall *calls;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
tagRICHTYPE *GetTypeWithId(unsigned id);
}

// Adds a virtual call to the list of its class. Entries no longer in use are taken first.
// @ 0x10053730 exact
void AddVirtualCallForClass(unsigned id, tagCALLGRAPHNODE *node, tagSYMBOL *symbol, unsigned site, VirtualCall *&freeCalls)
{
    VirtualCall *call = freeCalls;
    if (!call)
        call = (VirtualCall *)getmem(0x2a, sizeof(VirtualCall));
    else
        freeCalls = call->next;
    call->node = node;
    call->symbol = symbol;
    call->site = site;
    tagRICHTYPE *type = TypeSystem::GetTypeWithId(id);
    call->next = type->calls;
    type->calls = call;
}

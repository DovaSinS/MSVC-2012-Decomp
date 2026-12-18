#include "ip-restrict.h"

class BottomUpInformation {
public:
    bool get_ipIsRestrict();
    void set_ipIsRestrict(bool value);
};

struct tagCALLGRAPHNODE {
    void *field_0;
    tagSYMBOL *symbol;
    char field_8[0x48];
    BottomUpInformation summary;
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *entry;
};

int WpaEntryParamIsAlmostRestrict(tagSYMBOL *entry, int number);
int WpaWpaParamIsRestrict(tagSYMBOL *entry, unsigned char number);
void WpaFinalizeRestrictParamInfo(tagSYMBOL *entry);

namespace InterProceduralRestrictAnalysis {

class RestrictnessNode {
protected:
    tagSYMBOL *symbol;
public:
    virtual bool IsRestrict() = 0;
};

class FunctionRestrictnessNode : public RestrictnessNode {
public:
    virtual bool IsRestrict();
    virtual void SetRestrictness(bool value);
};

class SymbolRestrictnessNode : public RestrictnessNode {
    bool restricted;
public:
    virtual bool IsRestrict();
};

class ParameterRestrictnessNode : public RestrictnessNode {
    int number;
public:
    virtual bool IsRestrict();
};

class ParameterPreservesRestrictnessNode : public RestrictnessNode {
    int number;
public:
    virtual bool IsRestrict();
};

// @ 0x101379e0 open regalloc: the original forms the summary address with lea ecx from eax; forcing the entry into eax still produces add followed by mov
bool FunctionRestrictnessNode::IsRestrict()
{
    return symbol->entry->summary.get_ipIsRestrict();
}

// @ 0x101afc00 exact
void FunctionRestrictnessNode::SetRestrictness(bool value)
{
    symbol->entry->summary.set_ipIsRestrict(value);
}

// @ 0x10137a60 exact
bool SymbolRestrictnessNode::IsRestrict()
{
    return restricted;
}

// @ 0x10137a10 exact
bool ParameterRestrictnessNode::IsRestrict()
{
    return bool(WpaWpaParamIsRestrict(symbol, (unsigned char)number));
}

// @ 0x10137a70 exact
bool ParameterPreservesRestrictnessNode::IsRestrict()
{
    return bool(WpaEntryParamIsAlmostRestrict(symbol, number));
}

// @ 0x10138460 exact
bool RestrictSolver::InitializeTopDown(tagCALLGRAPHNODE *, bool)
{
    return false;
}

// @ 0x10138440 exact
void RestrictSolver::FinalizeNode(tagCALLGRAPHNODE *node)
{
    WpaFinalizeRestrictParamInfo(node->symbol);
}

}

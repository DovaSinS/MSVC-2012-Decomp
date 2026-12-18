// build: /Ob1
// Exception regions and the visitors that propagate thrown-type information.
struct tagBV;
struct tagCALLGRAPHNODE;
void SbvOr(tagBV *dst, tagBV *src);
void SbvSetBit(tagBV *bv, unsigned long bit);

namespace InterProceduralExceptionOptimization {

class CppEHRegionNode {
public:
    CppEHRegionNode *next;
    CppEHRegionNode *firstCatch;
    int field_8;
    CppEHRegionNode *tryRegion;
    CppEHRegionNode *nextCatch;
    CppEHRegionNode *firstChild;
    CppEHRegionNode *parent;
    char field_1c[8];
    tagBV *cumulativeThrownTypes;
    int field_28;
    unsigned short regionNumber;
    unsigned short field_2e;
    unsigned regionFlags;
    unsigned char field_34 : 2;
    unsigned char unknownCumulative : 1;
    unsigned char unknownInFlight : 1;
    unsigned char : 3;
    unsigned char dead : 1;

    bool IsRoot() const;
    bool IsTry() const;
    bool IsCatch() const;
    void SetIsDead(bool value);
    bool SetHasUnknownInFlightThrownTypes();
    bool GetHasUnknownInFlightThrownTypes();
    bool SetHasUnknownCumulativeThrownTypes(bool value);
    bool GetChildCumulativeThrownTypes(tagBV *types);
    void SetTryRegion(CppEHRegionNode *region);
};

// @ 0x10138bd0 exact
bool CppEHRegionNode::IsRoot() const
{
    return (regionFlags & 0xf00) == 0x100;
}

// @ 0x1013a380 exact
bool CppEHRegionNode::IsTry() const
{
    return (regionFlags & 0xf00) == 0x200;
}

// @ 0x10138bb0 exact
bool CppEHRegionNode::IsCatch() const
{
    return (regionFlags & 0xf00) == 0x300;
}

// This specialization only clears the flag; the argument is unused.
// @ 0x10139f90 exact
void CppEHRegionNode::SetIsDead(bool)
{
    dead = 0;
}

// @ 0x10139d60 exact
bool CppEHRegionNode::SetHasUnknownInFlightThrownTypes()
{
    bool wasUnknown = unknownInFlight;
    unknownInFlight = 1;
    return !wasUnknown;
}

// @ 0x10138b50 open schedule: the build reloads ecx after stepping to the parent instead of at the IsCatch loop head, even with block order forced
bool CppEHRegionNode::GetHasUnknownInFlightThrownTypes()
{
    CppEHRegionNode *node = this;
    while (!node->IsCatch() && !node->IsRoot())
        node = node->parent;
    return node->unknownInFlight;
}

// @ 0x101389c0 exact
bool CppEHRegionNode::SetHasUnknownCumulativeThrownTypes(bool value)
{
    bool wasUnknown = unknownCumulative;
    unknownCumulative = value;
    return !wasUnknown;
}

// @ 0x101389f0 forced 0,5,6,8,9,1,2,4,7,3
bool CppEHRegionNode::GetChildCumulativeThrownTypes(tagBV *types)
{
    for (CppEHRegionNode *child = firstChild; child; child = child->next) {
        if (child->unknownCumulative)
            return true;
        if (child->cumulativeThrownTypes)
            SbvOr(types, child->cumulativeThrownTypes);
    }
    return false;
}

// @ 0x1013a340 forced 0,6,7,1,2,4,5,3
void CppEHRegionNode::SetTryRegion(CppEHRegionNode *region)
{
    nextCatch = 0;
    tryRegion = region;
    CppEHRegionNode *tail = region->firstCatch;
    while (tail && tail->nextCatch)
        tail = tail->nextCatch;
    if (tail)
        tail->nextCatch = this;
    else
        region->firstCatch = this;
}

class PropagateThrownTypesVisitor {
    char field_4[8];
    unsigned char changed : 1;
public:
    virtual void VisitRoot(CppEHRegionNode *node);
    void VisitNodeHelperWithChange(CppEHRegionNode *node);
    bool VisitNodeHelper(CppEHRegionNode *node);
};

// @ 0x10138840 exact
void PropagateThrownTypesVisitor::VisitRoot(CppEHRegionNode *node)
{
    VisitNodeHelperWithChange(node);
}

// @ 0x10138850 exact
void PropagateThrownTypesVisitor::VisitNodeHelperWithChange(CppEHRegionNode *node)
{
    if (VisitNodeHelper(node))
        changed = 1;
}

class PropagateInFlightThrownTypesVisitor {
public:
    virtual void VisitTry(CppEHRegionNode *node);
    void VisitNodeHelper(CppEHRegionNode *node);
};

// @ 0x10138ac0 exact
void PropagateInFlightThrownTypesVisitor::VisitTry(CppEHRegionNode *node)
{
    VisitNodeHelper(node);
}

class CollectDeadCatchesVisitor {
    tagBV *deadCatches;
public:
    virtual void VisitCatch(CppEHRegionNode *node);
};

// @ 0x10139cf0 forced 0,2,1
void CollectDeadCatchesVisitor::VisitCatch(CppEHRegionNode *node)
{
    if (node->dead)
        SbvSetBit(deadCatches, node->regionNumber);
}

class ThrownExceptionSolver {
public:
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *node);
};

// @ 0x10138770 exact
bool ThrownExceptionSolver::InitializeBottomUp(tagCALLGRAPHNODE *)
{
    return true;
}

}

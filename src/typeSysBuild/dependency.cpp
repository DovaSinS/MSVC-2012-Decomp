// The type-information dependency visitor: it puts a type index on the transitive-closure work list.
#include "fleet/tuple_s077.h"
#include "leaves.h"

#pragma pack(push, 1)
struct lfClass { char field_0[6]; unsigned long field_6; unsigned long field_a; unsigned long field_e; };
struct lfMFunc { char field_0[2]; unsigned long field_2; char field_6[4]; unsigned long field_a; char field_e[4]; unsigned long field_12; };
struct lfArgList { char field_0[2]; unsigned long count; unsigned long items[1]; };
struct SYMTYPE { char field_0[2]; unsigned short kind; unsigned long field_4; unsigned long field_8; };
struct lfPointer { char field_0[2]; unsigned long field_2; unsigned long field_6; SYMTYPE sym; };
#pragma pack(pop)

namespace TypeSystem {

class TransitiveClosure {
    template<typename T, typename V> friend void WalkDependenciesOfEnumRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfArrayRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfVirtualBaseClassLeaf(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfProcedureRecord(T*, V&);
    void AddToWorkList(unsigned);
    template<typename T, typename V> friend void WalkDependenciesOfClassRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfMemberFunctionRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfFunctionArgumentList(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfBaseSymbol(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfPointerRecord(T*, V&);
};

class TIDependencyVisitor { public: void* field_0; TransitiveClosure* field_4; };

// @ 0x101a5720 open frame: the build omits the stack word reserved across AddToWorkList
template<typename T, typename V>
void WalkDependenciesOfEnumRecord(T *p, V &v)
{
    if (p->leaf == 0x1507 && !p->underlyingType)
        p->underlyingType = 0x74; // T_INT4
    v.field_4->AddToWorkList(p->underlyingType);
}
template void WalkDependenciesOfEnumRecord(lfEnum *, TIDependencyVisitor &);

// @ 0x101302c0 open frame: the original reserves a stack word with push ecx and releases it after AddToWorkList
template<typename T, typename V>
void WalkDependenciesOfArrayRecord(T *p, V &v)
{
    v.field_4->AddToWorkList(p->elementType);
}
template void WalkDependenciesOfArrayRecord(const lfArray *, TIDependencyVisitor &);

// @ 0x101acac0 open frame: the build omits the push/pop ecx pair around the work list call
template<typename T, typename V>
void WalkDependenciesOfVirtualBaseClassLeaf(T *p, V &v)
{
    v.field_4->AddToWorkList(p->baseType);
}
template void WalkDependenciesOfVirtualBaseClassLeaf(const lfVBClass *, TIDependencyVisitor &);

// @ 0x101308c0 open frame: the original reserves an extra stack word before saving esi and edi
template<typename T, typename V>
void WalkDependenciesOfProcedureRecord(T *p, V &v)
{
    v.field_4->AddToWorkList(p->returnType);
    v.field_4->AddToWorkList(p->argumentList);
}
template void WalkDependenciesOfProcedureRecord(const lfProc *, TIDependencyVisitor &);

// @ 0x101e6bf0 open other: the original reserves and releases a 4-byte stack slot (push/pop ecx) that the build omits
template<typename T, typename V>
void WalkDependenciesOfClassRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_6);
}
template void WalkDependenciesOfClassRecord<lfClass const, TIDependencyVisitor>(lfClass const*, TIDependencyVisitor&);

// @ 0x101e6cb0 open other: the original reserves and releases a 4-byte stack slot (push/pop ecx) that the build omits
template<typename T, typename V>
void WalkDependenciesOfMemberFunctionRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_a);
    v.field_4->AddToWorkList(p->field_2);
    v.field_4->AddToWorkList(p->field_12);
}
template void WalkDependenciesOfMemberFunctionRecord<lfMFunc const, TIDependencyVisitor>(lfMFunc const*, TIDependencyVisitor&);

// @ 0x101e6c30 open regalloc: the original saves edi in the prologue; the build saves it after the loop's early-out
template<typename T, typename V>
void WalkDependenciesOfFunctionArgumentList(T* p, V& v)
{
    for (unsigned long i = 0; i < p->count; ++i)
        v.field_4->AddToWorkList(p->items[i]);
}
template void WalkDependenciesOfFunctionArgumentList<lfArgList const, TIDependencyVisitor>(lfArgList const*, TIDependencyVisitor&);

// @ 0x101e6bb0 open other: the original reserves and releases a 4-byte stack slot (push/pop ecx) that the build omits
template<typename T, typename V>
void WalkDependenciesOfBaseSymbol(T* p, V& v)
{
    const unsigned long* ti = &p->field_4;
    if (p->kind == 0x110b)
        ti = &p->field_8;
    v.field_4->AddToWorkList(*ti);
}
template void WalkDependenciesOfBaseSymbol<SYMTYPE const, TIDependencyVisitor>(SYMTYPE const*, TIDependencyVisitor&);

// @ 0x101e6d10 open other: the original reserves and releases a 4-byte stack slot (push/pop ecx) that the build omits
template<typename T, typename V>
void WalkDependenciesOfPointerRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_2);
    unsigned long tag = p->field_6;
    if ((tag & 0xe0) == 0 && (tag & 0x1f) == 4)
        WalkDependenciesOfBaseSymbol(&p->sym, v);
}
template void WalkDependenciesOfPointerRecord<lfPointer const, TIDependencyVisitor>(lfPointer const*, TIDependencyVisitor&);

}

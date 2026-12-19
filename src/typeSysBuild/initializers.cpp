// One-word global initialisers from typeSysBuild.obj: each clears the
// wrapped global it names. The functions carry their addresses.
class ValidateNoWorkerWrite {};
struct tagBV;
struct tagRICHTYPE;
template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};
namespace std {
template <class T1, class T2> struct pair {};
template <class T> struct hash {};
template <class T> struct equal_to {};
template <class K, class V, class H, class Eq, class A> class unordered_map {};
template <class T, class A> class vector {};
}
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0x22, tagRICHTYPE *> > TypeTable;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<0x25, std::pair<unsigned int, tagRICHTYPE *> > > PrimitiveTypeMap;
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
namespace TypeSystem {
class Builder;
class LookupContext {
public:
    static AccessControlled<PrimitiveTypeMap *, ValidateNoWorkerWrite> primitiveTI2TypeMap;
};
extern AccessControlled<int, ValidateNoWorkerWrite> SymbolRichTypesPopulated;
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
extern AccessControlled<int, ValidateNoWorkerWrite> sawVirtualFunction;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
}

// @ 0x10294e60 exact
void sub_10294e60()
{
    TypeSystem::LookupContext::primitiveTI2TypeMap.value = 0;
}

// @ 0x10294e70 exact
void sub_10294e70()
{
    TypeSystem::SymbolRichTypesPopulated.value = 0;
}

// @ 0x10294e80 exact
void sub_10294e80()
{
    TypeSystem::builder.value = 0;
}

// @ 0x10294e90 exact
void sub_10294e90()
{
    TypeSystem::conflictingTypeIDs.value = 0;
}

// @ 0x10294ea0 exact
void sub_10294ea0()
{
    TypeSystem::sawVirtualFunction.value = 0;
}

// @ 0x10294eb0 exact
void sub_10294eb0()
{
    TypeSystem::typeTable.value = 0;
}

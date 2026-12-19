// One-word global initialisers from symbolemission.obj: each clears the
// wrapped global it names. The functions carry their addresses.
class ValidateNoWorkerWrite {};
struct tagMOD;
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
class SymbolEmission {
public:
    static AccessControlled<tagMOD *, ValidateNoWorkerWrite> CompilerGeneratedModule;
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// @ 0x10294e40 exact
void sub_10294e40()
{
    SymbolEmission::CompilerGeneratedModule.value = 0;
}

// @ 0x10294e50 exact
void sub_10294e50()
{
    SymbolEmission::DeferSymbolEmission.value = 0;
}

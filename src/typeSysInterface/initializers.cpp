// One-word global initialisers from typeSysInterface.obj. The functions
// carry their addresses; the TypeSystem globals are named, the two
// address-named ones are not.
class ValidateNoWorkerWrite {};
struct tagBV;
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
namespace TypeSystem {
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> typeOptCfgFileName;
}
extern int g_103f34e4, g_103f35ec;

// @ 0x10294ec0 exact
void sub_10294ec0()
{
    g_103f34e4 = 0x2004;
}

// @ 0x10294ed0 exact
void sub_10294ed0()
{
    g_103f35ec = 0x8000;
}

// @ 0x10294ee0 exact
void sub_10294ee0()
{
    TypeSystem::closenessExceptions.value = 0;
}

// @ 0x10294f10 exact
void sub_10294f10()
{
    TypeSystem::fEasyDebugHelper.value = 0;
}

// @ 0x10294f20 exact
void sub_10294f20()
{
    TypeSystem::fTypesAreClosedByDefault.value = 0;
}

// @ 0x10294f50 exact
void sub_10294f50()
{
    TypeSystem::typeOptCfgFileName.value = 0;
}

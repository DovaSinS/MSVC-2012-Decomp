// Destructor thunks registered by the imeta initialisers in
// initializers.cpp: the atexit machinery presets ecx with the holder
// object, and each thunk tail-calls its destructor. The functions carry
// their addresses.
struct ICLRMetaHost;
struct ICLRMetaHostPolicy;
struct ICLRStrongName;
extern unsigned char g_103fba04;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void *);
namespace LegacyActivationShim {
namespace Util {
struct RuntimeInfo;
class ZeroInitGlobalHMODULEHolder {
public:
    operator void *() const { return value; }
    void *value;
};
extern ZeroInitGlobalHMODULEHolder g_hModMscoreeHolder;
template <class T> class ZeroInitGlobalReleaseHolder {
public:
    ~ZeroInitGlobalReleaseHolder();
};
} // namespace Util
} // namespace LegacyActivationShim
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRMetaHost *> MetaHostHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> MetaHostPolicyHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRStrongName *> StrongNameHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<LegacyActivationShim::Util::RuntimeInfo *>
    RuntimeInfoHolder;

// @ 0x10297800 exact
void __fastcall sub_10297800(MetaHostHolder *self)
{
    self->MetaHostHolder::~MetaHostHolder();
}

// @ 0x10297810 exact
void __fastcall sub_10297810(MetaHostPolicyHolder *self)
{
    self->MetaHostPolicyHolder::~MetaHostPolicyHolder();
}

// @ 0x10297820 exact
void __fastcall sub_10297820(StrongNameHolder *self)
{
    self->StrongNameHolder::~StrongNameHolder();
}

// @ 0x10297830 exact
void sub_10297830()
{
    if (g_103fba04)
    {
        FreeLibrary(LegacyActivationShim::Util::g_hModMscoreeHolder);
        g_103fba04 = 0;
    }
}

// @ 0x10297850 exact
void __fastcall sub_10297850(RuntimeInfoHolder *self)
{
    self->RuntimeInfoHolder::~RuntimeInfoHolder();
}

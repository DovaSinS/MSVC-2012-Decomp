// build: ltcg /GS /EHs-c- /Ob1
#include "activation.h"

namespace LegacyActivationShim { namespace Util {
extern ICLRMetaHost *g_pCLRMetaHost;
extern ICLRMetaHostPolicy *g_pCLRMetaHostPolicy;
extern ICLRStrongName *g_pCLRStrongName;
extern ZeroInitGlobalReleaseHolder<ICLRMetaHost *> g_hCLRMetaHost;
extern ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> g_hCLRMetaHostPolicy;
extern ZeroInitGlobalReleaseHolder<ICLRStrongName *> g_hCLRStrongName;

// As in holders.cpp, both operands of each specialization are fixed globals.
template<> void ZeroInitGlobalHolder<ICLRMetaHost *, DoNothingHelper<ICLRMetaHost *>,
    ReleaseHelper<ICLRMetaHost *> >::Assign(ICLRMetaHost *const &)
{
    if (g_hCLRMetaHost.assigned)
        g_hCLRMetaHost.value->Release();
    g_hCLRMetaHost.value = g_pCLRMetaHost;
    g_hCLRMetaHost.assigned = true;
}

template<> void ZeroInitGlobalHolder<ICLRMetaHostPolicy *, DoNothingHelper<ICLRMetaHostPolicy *>,
    ReleaseHelper<ICLRMetaHostPolicy *> >::Assign(ICLRMetaHostPolicy *const &)
{
    if (g_hCLRMetaHostPolicy.assigned)
        g_hCLRMetaHostPolicy.value->Release();
    g_hCLRMetaHostPolicy.value = g_pCLRMetaHostPolicy;
    g_hCLRMetaHostPolicy.assigned = true;
}

template<> void ZeroInitGlobalHolder<ICLRStrongName *, DoNothingHelper<ICLRStrongName *>,
    ReleaseHelper<ICLRStrongName *> >::Assign(ICLRStrongName *const &)
{
    if (g_hCLRStrongName.assigned)
        g_hCLRStrongName.value->Release();
    g_hCLRStrongName.value = g_pCLRStrongName;
    g_hCLRStrongName.assigned = true;
}

// @ 0x1013e5b0 forced 0,1,2,5/3,4
long CallCLRCreateInstance(const _GUID &cls, const _GUID &iid, void **out)
{
    HINSTANCE__ *module = 0;
    long hr = GetMSCOREE(&module);
    if (hr < 0)
        return hr;
    typedef long (__stdcall *Create)(const _GUID &, const _GUID &, void **);
    Create create = (Create)GetProcAddress(module, "CLRCreateInstance");
    if (create)
        return create(cls, iid, out);
    long error = GetLastError();
    return error <= 0 ? error : 0x80070000 | (error & 0xffff);
}

#pragma strict_gs_check(on)
// @ 0x1013e310 exact
long GetCLRMetaHost(ICLRMetaHost **out)
{
    long hr = 0;
    if (!g_pCLRMetaHost) {
        ICLRMetaHost *host = 0;
        hr = CallCLRCreateInstance(CLSID_CLRMetaHost, IID_ICLRMetaHost, (void **)&host);
        if (hr < 0)
            return hr;
        Holder<ICLRMetaHost *, DoNothingHelper<ICLRMetaHost *>, ReleaseHelper<ICLRMetaHost *> > guard(host);
        if (!InterlockedCompareExchange((volatile long *)&g_pCLRMetaHost, (long)host, 0)) {
            g_hCLRMetaHost.assigned = false;
            g_hCLRMetaHost.Assign(g_pCLRMetaHost);
            guard.suppressed = guard.assigned;
        }
    }
    *out = g_pCLRMetaHost;
    return hr;
}

// @ 0x1013e520 exact
long GetCLRMetaHostPolicy(ICLRMetaHostPolicy **out)
{
    long hr = 0;
    if (!g_pCLRMetaHostPolicy) {
        ICLRMetaHostPolicy *host = 0;
        hr = CallCLRCreateInstance(CLSID_CLRMetaHostPolicy, IID_ICLRMetaHostPolicy, (void **)&host);
        if (hr < 0)
            return hr;
        Holder<ICLRMetaHostPolicy *, DoNothingHelper<ICLRMetaHostPolicy *>, ReleaseHelper<ICLRMetaHostPolicy *> > guard(host);
        if (!InterlockedCompareExchange((volatile long *)&g_pCLRMetaHostPolicy, (long)host, 0)) {
            g_hCLRMetaHostPolicy.assigned = false;
            g_hCLRMetaHostPolicy.Assign(g_pCLRMetaHostPolicy);
            guard.suppressed = guard.assigned;
        }
    }
    *out = g_pCLRMetaHostPolicy;
    return hr;
}

#pragma strict_gs_check(off)
// @ 0x1013dc50 forced 0,1,2,3,4,6,7,5
long GetCLRStrongName(ICLRStrongName **out)
{
    long hr = 0;
    if (!g_pCLRStrongName) {
        ICLRRuntimeInfo *runtime = 0;
        hr = GetCLRRuntimeInfo(&runtime, 0, 0, 0, 0);
        if (hr < 0)
            return hr;
        ICLRStrongName *name;
        hr = runtime->GetInterface(CLSID_CLRStrongName, IID_ICLRStrongName, (void **)&name);
        if (hr < 0)
            return hr;
        if (!InterlockedCompareExchange((volatile long *)&g_pCLRStrongName, (long)name, 0)) {
            g_hCLRStrongName.assigned = false;
            g_hCLRStrongName.Assign(g_pCLRStrongName);
        } else {
            name->Release();
        }
    }
    *out = g_pCLRStrongName;
    return hr;
}
} }

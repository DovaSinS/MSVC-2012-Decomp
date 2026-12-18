// Lazy creation of the vectoriser's diagnostic manager.
#include "vect.h"

struct tagFUNC;
class VectorizerDiagnosticManager {
public:
    static VectorizerDiagnosticManager *__fastcall Init();
    char filler[0x14];
};
struct DiagOptions { char pad[0x398]; unsigned value; };

struct DiagTls {
    char field_0[0x850];
    DiagOptions *options;       // 0x850
    char field_854[0xdccc - 0x854];
    tagFUNC *func;              // 0xdccc
    char field_dcd0[0xf5b0 - 0xdcd0];
    VectorizerDiagnosticManager *manager;   // 0xf5b0
};

extern __declspec(thread) DiagTls tls_0;

template <int Pool, class T, class A1, class A2, class A3>
T *__fastcall Allocate(A1 a1, A2 &&a2, A3 &&a3);

// @ 0x10164d40 open other: taking the address of a thread-local state forces the fs:[0] TLS model, the original uses fs:[0x2c]
VectorizerDiagnosticManager *__fastcall VectorizerDiagnosticManager::Init()
{
    if (tls_0.manager != 0)
        return tls_0.manager;
    unsigned value = tls_0.options->value;
    unsigned v1 = (value >> 0x10) & 0xf;
    unsigned v2 = (value >> 0x17) & 0xf;
    tls_0.manager = Allocate<33, VectorizerDiagnosticManager, tagFUNC *&, unsigned, unsigned>(
        tls_0.func, static_cast<unsigned &&>(v1), static_cast<unsigned &&>(v2));
    return tls_0.manager;
}

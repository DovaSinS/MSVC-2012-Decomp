// build: /O2
// COM reference counting for the DPC include handlers, from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

struct IntrinsicsIncludeHandler {
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

// @ 0x1022acb0 exact
unsigned long __stdcall IntrinsicsIncludeHandler::AddRef() { return 2; }

// @ 0x102365f0 exact
unsigned long __stdcall IntrinsicsIncludeHandler::Release() { return 1; }

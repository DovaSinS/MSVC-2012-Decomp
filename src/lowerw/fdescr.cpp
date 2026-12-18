// Function-descriptor helpers in lowerw.obj.
#include "fleet/lowerw_s007.h"

extern __declspec(thread) int tls_123f4;

// @ 0x101b1e40 exact
unsigned short __fastcall WvmFuncDescrType()
{
    return tls_123f4 ? 0 : 5;
}

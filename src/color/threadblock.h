// For files built with `ltcg`: a one-file link shows offsets in the thread's block instead of names, so the block is
// laid out here as in the original, where eight other bytes come before tlsContext.
#pragma once
#include "coloring.h"

struct ThreadBlock {
    int field_0[2];
    CContext context;
};

__declspec(thread) ThreadBlock tls_0;
#define tlsContext tls_0.context

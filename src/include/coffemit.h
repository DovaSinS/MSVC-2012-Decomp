// COFF object-file emission structures (coffemit.obj).
#pragma once

// The per-object header passed to CoffGetFileName / CoffGetFileNameLength.
struct CoffHdr {
    char* name;
};

// build: /EHs-c-
#include <stdio.h>

extern __declspec(thread) char tls_1858[0x1020];

// @ 0x1014ece0 exact
char *MscConvertConstantValueToName(unsigned char *data, int size, int *length)
{
    *length = size * 2;
    for (int i = 0; i < size; ++i)
        sprintf_s(tls_1858 + 2 * i, sizeof(tls_1858) - 2 * i, "%.2x", data[size - 1 - i]);
    return tls_1858;
}

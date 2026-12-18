// String-value comparison.
#include "fleet/reader_s073.h"

// @ 0x101e23b0 open other: the end-to-start comparison loop and the trailing-zero scan do not match yet
int RdrStrcmpValue(char *a, char *b, unsigned n)
{
    while (n) {
        int d = (unsigned char)a[n - 1] - (unsigned char)b[n - 1];
        if (d)
            return d < 0 ? -1 : 1;
        n--;
    }
    return 1;
}

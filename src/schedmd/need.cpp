// When to schedule.
#include "tuple.h"

extern __declspec(thread) int tls_1073c;

// @ 0x101a4330 exact
int SchmdFuncNeedSchedule(tagFUNC *func, int)
{
    return tls_1073c != 1;
}

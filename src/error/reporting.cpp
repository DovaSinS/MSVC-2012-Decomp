// Selecting how errors are reported, and reporting a fatal failure.
#include "er.h"

// @ 0x101ed7f0 exact
void SetErrorReportingMode()
{
    if (ErrorReportingQueueFlag.value)
        g_103fba44 = 2;
    else if (ErrorReportingPromptFlag.value)
        g_103fba44 = 1;
    else if (ErrorReportingSendFlag.value)
        g_103fba44 = 3;
    else
        g_103fba44 &= ~(ErrorReportingNoneFlag.value ? -1 : 0);
}

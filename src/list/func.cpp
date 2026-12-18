// Per-function listing setup.
#include "fleet/list_s050.h"

// @ 0x1011d7b0 exact
void LiMdFuncInit(tagFUNC *)
{
    if (!tls_123f4)
        tls_98a4 = (tagListFuncTable *)&LiMdNativeFuncTable;
    else
        tls_98a4 = (tagListFuncTable *)&LiMdWvmFuncTable;
}

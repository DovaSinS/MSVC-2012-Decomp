#include "pogopdb.h"

// @ 0x10217380 exact
tagPGDSIMPLEPROBERECORD * __fastcall PogoReadSimpleProbe(tagPGDSIMPLEPROBERECORD *probe, tagPGDSIMPLECOUNTRECORD **count)
{
    void *value;
    if (g_103fa254)
        value = (void *)g_103fa254;
    else if (tls_1081c)
        value = tls_1081c->field_4;
    else
        value = tls_10814->field_28;
    return PogoDbReadSimpleProbeEx(probe, count, tls_10814, value);
}

// @ 0x102173d0 exact
tagPGDVALUEPROBERECORD * __fastcall PogoReadValueProbe(tagPGDVALUEPROBERECORD *probe, tagPGDVALUECOUNTRECORD **count)
{
    void *value;
    if (g_103fa254)
        value = (void *)g_103fa254;
    else if (tls_1081c)
        value = tls_1081c->field_4;
    else
        value = tls_10814->field_28;
    return PogoDbReadValueProbeEx(probe, count, tls_10814, value);
}

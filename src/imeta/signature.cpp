// Metadata signature copying.
#include "imeta.h"

// @ 0x101eecb0 open regalloc: the original keeps pbSig in ebx, the running offset in esi and pcch in edi and uses a 0x14-byte frame; this build spills them differently and shares the element type with the loop count
unsigned long __fastcall IMetaCopySubSignature(tagCILMETASCOPE *srcScope,
    tagCILMETASCOPE *dstScope, const unsigned char *pbSig,
    const unsigned char *pbOut, unsigned long cch, unsigned long *pcch)
{
    unsigned long val = 0;
    unsigned long n = IMetaCopyElementType(srcScope, dstScope, pbSig, pbOut,
                                           cch, pcch, (CorElementType *)&val);
    unsigned long sig = n;
    unsigned long outPos = n;
    unsigned long sz;

    if ((long)val < 0xf || val == 0x18 || val == 0x19 || val == 0x16 || val == 0x1c) {
        /* done */
    } else if (val == 0x15) {
        sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                     pbOut, cch - sig, pcch);
        sz = CorSigUncompressData(pbSig + sig, &val);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        while (val--)
            sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                         pbOut, cch - sig, pcch);
    } else if (val > 0x15) {
        if (val == 0x1b) {
            sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                         pbOut, cch - sig, pcch);
        } else if (val == 0x1d) {
            sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                         pbOut, cch - sig, pcch);
            sz = CorSigUncompressData(pbSig + sig, &val);
            memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
            outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        } else if (val == 0x1e) {
            sz = CorSigUncompressSignedInt(pbSig + sig, (int *)&val);
            memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
            outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        } else {
            assert((const unsigned short *)g_1003a830, 0xafd);
        }
    } else if (val <= 0x10) {
        sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                     pbOut, cch - sig, pcch);
        sz = CorSigUncompressData(pbSig + sig, &val);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
    } else if (val <= 0x12) {
        sig += IMetaCopySigToken(srcScope, dstScope, pbSig + sig,
                                 pbOut, cch - sig, pcch);
    } else if (val == 0x13) {
        sz = CorSigUncompressSignedInt(pbSig + sig, (int *)&val);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
    } else if (val == 0x14) {
        sig += IMetaCopySubSignature(srcScope, dstScope, pbSig + sig,
                                     pbOut, cch - sig, pcch);
        unsigned long rank, loCount;
        sz = CorSigUncompressData(pbSig + sig, &rank);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        sz = CorSigUncompressData(pbSig + sig, &val);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        while (val--) {
            sz = CorSigUncompressData(pbSig + sig, &rank);
            memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
            outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        }
        sz = CorSigUncompressData(pbSig + sig, &loCount);
        memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
        outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        while (loCount--) {
            sz = CorSigUncompressSignedInt(pbSig + sig, (int *)&rank);
            memcpy((unsigned char *)pbOut + *pcch, pbSig + sig, sz);
            outPos += sz; *pcch = outPos; sig += sz; outPos = sig;
        }
    } else {
        assert((const unsigned short *)g_1003a830, 0xb31);
    }

    if (sig > cch)
        assert((const unsigned short *)g_1003a830, 0xb83);
    return sig;
}

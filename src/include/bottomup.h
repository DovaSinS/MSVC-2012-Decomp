#pragma once

struct tagBV;
struct tagPARAMPTRGSINFO;

// Interprocedural summaries. A property is available only when its guard succeeds.
class BottomUpInformation {
    unsigned char field_0[0x10];
    tagBV *ipKilledRegsBv;
    tagBV *ipNotGlobalParamsBv;
    tagBV *ipReturnedParamsBv;
    tagBV *ipKillDerefParamsBv;
    tagBV *ipRefDerefParamsBv;
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;
    unsigned ipSecureParamsBv;
    unsigned deadParamMap;
    unsigned char field_30[8];
    unsigned char ipParamPtrGSInfoCount;
    unsigned char : 4;
    unsigned char ipPtlInlineeNoReturn : 1;
    unsigned char : 3;
    unsigned char : 1;
    unsigned char ipRecursive : 1;
    unsigned char : 1;
    unsigned char ipIsNoReturn : 1;
    unsigned char : 2;
    unsigned char ipIsRestrict : 1;

    bool CanReadRealValue();
    bool CanWriteRealValue();
public:
    tagBV *get_ipKilledRegsBv();
    void set_ipKilledRegsBv(tagBV *regs) {
        if (CanWriteRealValue())
            ipKilledRegsBv = regs;
    }
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    tagPARAMPTRGSINFO *get_ipParamPtrGSInfo();
    unsigned get_ipSecureParamsBv();
    unsigned get_deadParamMap();
    unsigned char get_ipParamPtrGSInfoCount();
    bool get_ipPtlInlineeNoReturn();
    bool get_ipIsNoReturn();
    bool get_ipIsRestrict();
    void set_ipRecursive(bool value);
    void set_ipIsNoReturn(bool value);
    void set_ipIsRestrict(bool value);
};

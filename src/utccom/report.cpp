// Error-reporting helpers (utccom.obj).
enum __MIDL___MIDL_itf_objint_0000_0022_0001 { kError = 4, kFatal = 5, kMessage = 2 };

void __fastcall UtcCOMReportError(__MIDL___MIDL_itf_objint_0000_0022_0001,
                                  unsigned __int64, unsigned __int64,
                                  unsigned short *, unsigned long);

// @ 0x10224ef0 open other: the original reserves 12 bytes of stack with sub esp,0xc for
// the second __int64 argument without writing them; every 5-argument declaration I tried
// emits explicit pushes instead, and a 12-byte struct-by-value adds copies and register saves.
void __fastcall UtcCOMReportError1(unsigned __int64 a, unsigned short *b)
{
    unsigned __int64 spare;
    UtcCOMReportError(kError, a, spare, b, 0);
}

// @ 0x10224f10 open other: see UtcCOMReportError1
void __fastcall UtcCOMReportFatal(unsigned __int64 a, unsigned short *b)
{
    unsigned __int64 spare;
    UtcCOMReportError(kFatal, a, spare, b, 0);
}

// @ 0x10224f30 open other: see UtcCOMReportError1
void __fastcall UtcCOMReportMessage(unsigned __int64 a, unsigned short *b)
{
    unsigned __int64 spare;
    UtcCOMReportError(kMessage, a, spare, b, 0);
}

// build: ltcg
// The exception filter for the error-reporting exception handler.

struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;
    unsigned long rest[20];
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};

void __fastcall SetErrorReportingMode();
void __fastcall DisplayExceptionInformation(unsigned long, _EXCEPTION_POINTERS *);
void __fastcall report_failure();

// The real filter lives in another object.  Defining it here (with whole-program
// optimisation) lets the compiler give the call the register-passed convention that
// the original build used, while keeping the public cdecl name.
__declspec(noinline) long __cdecl ErrorReportingFilter(_EXCEPTION_POINTERS *ep)
{
    return ep ? 1 : 0;
}

// @ 0x101ed8d0 exact
__declspec(dllexport) long __cdecl error_reporting_filter_core(_EXCEPTION_POINTERS *ep)
{
    SetErrorReportingMode();
    DisplayExceptionInformation(ep->ExceptionRecord->ExceptionCode, ep);
    report_failure();
    return ErrorReportingFilter(ep);
}

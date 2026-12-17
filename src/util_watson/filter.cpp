// Exception filters used by the Watson-style error reporting.
struct _EXCEPTION_POINTERS {
    void *ExceptionRecord;
    void *ContextRecord;
};

// @ 0x10224120 open other: the original switches stacks with hand-written prologue code (not expressible in plain C++)
long __cdecl StackExtendingFilter(_EXCEPTION_POINTERS *ep, long (__cdecl *filter)(_EXCEPTION_POINTERS *))
{
    return filter(ep);
}

// @ 0x10223c60 open other: 945 bytes of event, module list and stack-walk setup not reconstructed
long __cdecl ErrorReportingFilter(_EXCEPTION_POINTERS *ep)
{
    return 0;
}

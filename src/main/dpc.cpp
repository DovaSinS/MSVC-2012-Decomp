// DPC invocation helpers.
struct tagFUNC;
extern int AbortInProgress;
void __fastcall ExitPass(int);
void __fastcall WriteHLSLByteCode(tagFUNC *);
void __fastcall UseDwordAddressingMode(tagFUNC *);
void __fastcall EmitHLSL(tagFUNC *);
void __fastcall PublishFrame(void *);

class TlsState {
public:
    char pad[0xdcbc];
    int field_dcbc;
    char pad2[0xdcf4 - 0xdcbc - 4];
    int field_dcf4;
    char pad3[0x11598 - 0xdcf4 - 4];
    int field_11598;
};
extern __declspec(thread) TlsState tls_0;

void __fastcall startproc(void *);
void __fastcall ModStartFunction(void *);

// @ 0x101d44c0 open schedule: the original uses ebx as a zero register and saves/restores registers at different points
void __fastcall EmitDPCInvocation(tagFUNC *func)
{
    TlsState *st = &tls_0;
    if (st->field_11598)
        return;
    if (!AbortInProgress)
        ExitPass(0x80);
    st->field_dcbc = 0;
    WriteHLSLByteCode(func);
    st->field_dcbc = 0;
    void *p = *(void **)func;
    void *frame = *(void **)((char *)p + 0x58);
    if (frame)
        PublishFrame((char *)frame + 0x50);
}

// @ 0x101d45a0 open schedule: the original compares AbortInProgress with je, the build with jne
void __fastcall ProcessDPCInvocation(tagFUNC *func)
{
    TlsState *st = &tls_0;
    if (st->field_11598)
        return;
    if (st->field_dcf4) {
        if (!AbortInProgress)
            ExitPass(0x80);
        st->field_dcbc = 0;
        UseDwordAddressingMode(func);
        st->field_dcbc = 0;
        if (!AbortInProgress)
            ExitPass(0x80);
        st->field_dcbc = 0;
        EmitHLSL(func);
        st->field_dcbc = 0;
    }
}

// Post-process generated SEH code (1545-byte driver over instruction cases).
struct tagFUNC;

void __fastcall ComEhRecalcStates(void);
void __fastcall current_try(void);

// @ 0x101f9890 open other: large instruction-dispatch function; source shape not recovered
void __fastcall WvmPostProcessSEH(tagFUNC *func)
{
    ComEhRecalcStates();
}

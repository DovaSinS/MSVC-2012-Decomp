// Testing whether a method's signature says it returns by reference.
struct tagCILMETASCOPE { char pad[1]; };
struct SigInfo {
    char pad_0[8];
    unsigned char *sig;
    unsigned pad_c;
    unsigned token;
};
struct tagSYMBOL {
    char pad_0[0x54];
    SigInfo *info;
};

unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *p, unsigned long len);
int __fastcall IMetaIsConstructor(tagCILMETASCOPE *scope, unsigned token);
extern int tls_index;
extern __declspec(thread) tagCILMETASCOPE *tls_scopes[0x850 / 4];

// @ 0x10181a50 open other: the original reads the TLS array through fs:[0x2c] and branches to its two return-1 blocks; ours uses fs:[0] and a sete
int __fastcall WvmFuncReturnsByRef(tagSYMBOL *sym)
{
    unsigned char *sig = sym->info->sig;
    unsigned skipped = IMetaSkipSigModifier(sig + 4, *(unsigned *)sig);
    if (IMetaIsConstructor((tagCILMETASCOPE *)((char *)tls_scopes[0x850 / 4] + 0x2f4), sym->info->token))
        return 1;
    if (sig[4 + skipped] == 0x10)
        return 1;
    return 0;
}

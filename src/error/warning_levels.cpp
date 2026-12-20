// build: /Zc:wchar_t-
struct tagMOD {
    char field_0[0x394];
    unsigned flags;
    unsigned warningLevel() const { return (flags >> 7) & 7; }
};
extern __declspec(thread) tagMOD *tls_850;
int GetWarnLevel(int);
__declspec(noreturn) void assert(const unsigned short *, int);

enum WarningLevel { Default = 0, Always = 5, Disabled = 13, Enabled = 14 };

// @ 0x100fa4e0 forced 0,1,2,3,13,14,9,11,12,10,7/4,5,6,8
int WillEmitWarning(unsigned level, int code)
{
    int setting = GetWarnLevel(code);
    switch (setting) {
    case Default:
        if (tls_850->flags & 0x400)
            return 1;
        break;
    case 1: case 2: case 3: case 4:
        level = setting;
        break;
    case Disabled:
        return 0;
    default:
        // Keep the sign check so negative settings go directly to the assertion.
        if (setting > 0 && (setting == Always || setting == Enabled))
            return 1;
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0xa0);
    }
    return tls_850->warningLevel() >= level && level != 6;
}

// @ 0x101aaad0 open 91% regalloc: forcing caller to di still puts Disabled in esi instead of ebx and leaves the TLS index in ecx
short MergeInlineeWarning(short caller, short inlinee)
{
    short level = caller ? caller : tls_850->warningLevel() ? (short)tls_850->warningLevel() : Disabled;
    switch (level) {
    case 1: case 2: case 3: case 4:
        switch (inlinee) {
        case Default: case Enabled:
            return caller;
        case 1: case 2: case 3: case 4:
            return level > inlinee ? caller : inlinee;
        case Always: return Always;
        case Disabled: return Disabled;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x181);
        }
    case Always:
        if (inlinee == Disabled)
            return Disabled;
        return Always;
    case Disabled:
        return Disabled;
    case Enabled:
        return inlinee;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x18e);
    }
}

// Deciding whether a label tuple may be coalesced with its predecessor.
class Tuple {
public:
    char pad[0x2c];
    void *sym;                 // 2c
    char pad_30[8];            // 30
    int field_38;              // 38
};

struct Sym {
    char pad[0x35];
    unsigned char field_35;    // 35
    char pad_36[0x11];         // 36
    unsigned short field_47;   // 47
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned tls_dca8;

// @ 0x100b2e60 open regalloc: the build hoists the TLS load and uses different registers for t and sym
int __fastcall FgCantCoalesceLabel(Tuple *t)
{
    Sym *sym = (Sym *)t->sym;
    unsigned flag = sym->field_47 & 1;
    if (flag) {
        if (t->field_38)
            return 0;
    } else if (tls_1073c) {
        return tls_dca8;
    }
    unsigned char c = sym->field_35;
    if (!c)
        return 1;
    if (c <= 4)
        return tls_dca8;
    if (c == 0xc)
        return 1;
    if (c <= 7)
        return 1;
    if (c == 0x5a)
        return 1;
    return 0;
}

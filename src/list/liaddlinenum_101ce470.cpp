struct PrevLine {
    unsigned long line;
    PrevLine *next;
};

extern __declspec(thread) PrevLine *volatile tls_987c;
extern __declspec(thread) PrevLine *tls_9880;
char *__fastcall getmem(unsigned, unsigned);

// @ 0x101ce470 exact
void __fastcall LiAddLineNum(unsigned long line)
{
    if (!tls_987c || tls_987c->line > line) {
        PrevLine *entry = reinterpret_cast<PrevLine *>(getmem(sizeof(PrevLine), 8));
        entry->line = line;
        entry->next = tls_987c;
        tls_9880 = entry;
        tls_987c = entry;
    } else {
        if (tls_9880->line > line)
            tls_9880 = tls_987c;
        while (tls_9880->next && tls_9880->next->line <= line)
            tls_9880 = tls_9880->next;
        if (tls_9880->line != line) {
            PrevLine *entry = reinterpret_cast<PrevLine *>(getmem(sizeof(PrevLine), 8));
            entry->line = line;
            entry->next = tls_9880->next;
            tls_9880->next = entry;
            tls_9880 = entry;
        }
    }
}

struct TokenEntry {
    unsigned __int64 token;
    void *object;
    TokenEntry *next;
};
extern TokenEntry *g_103fa408[41];
char *getmem(unsigned, unsigned);

// @ 0x100f7d30 exact
void TkHashAdd(unsigned __int64 token, void *object)
{
    unsigned bucket = (unsigned)((token >> 2) % 41);
    TokenEntry *entry = (TokenEntry *)getmem(4, sizeof(TokenEntry));
    entry->next = g_103fa408[bucket];
    g_103fa408[bucket] = entry;
    entry->token = token;
    entry->object = object;
}

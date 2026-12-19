struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state, previous;
};
extern __declspec(thread) int tls_db14, tls_db1c, tls_db20, tls_db2c, tls_db30;
extern __declspec(thread) int tls_db34, tls_db38, tls_db3c, tls_db44, tls_db48, tls_db4c;
extern __declspec(thread) _eh_info *tls_db40;
extern __declspec(thread) _eh_info *tls_db50[32];

// @ 0x10098370 open 56% other: signed bucket index uses shifts and masking instead of idiv by 32
void ehstate_push(_eh_info *info)
{
    int state = tls_db2c++;
    info->state = state;
    info->previous = tls_db40 ? tls_db40->state : -1;
    // Spell out the remainder to retain the sign extension before division.
    _eh_info **bucket = &tls_db50[state - state / 32 * 32];
    info->hashNext = *bucket;
    *bucket = info;
    info->stackNext = tls_db40;
    tls_db40 = info;
}

// @ 0x100c5630 exact
void init_ehinfo()
{
    tls_db14 = 0;
    tls_db1c = 0;
    tls_db34 = 0;
    tls_db4c = 0;
    tls_db2c = 0;
    tls_db30 = 0;
    tls_db20 = 0;
    tls_db38 = 0;
    tls_db3c = 0;
    tls_db40 = 0;
    tls_db44 = 0;
    tls_db48 = 0;
    for (int i = 0; i < 32; ++i)
        tls_db50[i] = 0;
}

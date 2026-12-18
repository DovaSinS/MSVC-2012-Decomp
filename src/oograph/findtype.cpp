struct tagOONODE {
    char field_0[0x1c];
    tagOONODE *nextInBucket;
    unsigned token;
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
};
unsigned ooHashToken(unsigned token);

// The class graph node of a metadata token, or 0.
// @ 0x1013c9d0 forced 0,3,4,5,1,2
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token)
{
    for (tagOONODE *n = hash->buckets[ooHashToken(token)]; n; n = n->nextInBucket)
        if (n->token == token)
            return n;
    return 0;
}

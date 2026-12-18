struct tagGRAPH;
struct tagGRAPHNODE;
struct tagOONODE {
    char field_0[0x1c];
    tagOONODE *next;
    unsigned token;
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
    tagGRAPH *graph;
};
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);
tagGRAPHNODE *GrAllocNode(tagGRAPH *graph);
tagGRAPHNODE *GrInsertNode(tagGRAPH *graph, tagGRAPHNODE *node);
unsigned ooHashToken(unsigned token);

// The node of a type token, made and hashed when it is not there yet.
// @ 0x1013c500 exact
tagOONODE *ooAddType(tagOOHASH *hash, unsigned token)
{
    tagOONODE *node = ooFindType(hash, token);
    if (!node) {
        node = (tagOONODE *)GrAllocNode(hash->graph);
        GrInsertNode(hash->graph, (tagGRAPHNODE *)node);
        node->token = token;
        unsigned bucket = ooHashToken(token);
        node->next = hash->buckets[bucket];
        hash->buckets[bucket] = node;
    }
    return node;
}

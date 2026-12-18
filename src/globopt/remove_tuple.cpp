// Drop a tuple from the pending-removal list, then remove it from the instruction stream.
class Tuple;
struct tagGOPTLIST { tagGOPTLIST *next; Tuple *node; };
extern __declspec(thread) tagGOPTLIST *tls_de44;   // list of tuples still to be removed
tagGOPTLIST *GoptListRemove(tagGOPTLIST *, void *);
void Remove(Tuple *);

// @ 0x10156ee0 open layout: the body matches; the original moves the removal block to a cold section and orders mov ecx,esi before pop edi
void GoptRemove(Tuple *t)
{
    tagGOPTLIST *list = tls_de44;
    if (list)
        tls_de44 = GoptListRemove(list, t);
    Remove(t);
}

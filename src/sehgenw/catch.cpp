// The active try, catch and finally clauses share a stack and a free list.
struct tagEXCEPTINFO;
struct _eh_try_info;
struct _finally_info;
enum ClauseKind { TryClause, CatchClause, FinallyClause };
struct tagSEHINFO {
    union {
        _eh_try_info *tryInfo;
        tagEXCEPTINFO *catchInfo;
        _finally_info *finallyInfo;
    };
    ClauseKind kind;
    tagSEHINFO *next;         // +8
};
extern __declspec(thread) tagSEHINFO *tls_129a4;
extern __declspec(thread) tagSEHINFO *tls_129a8;
char *getmem(unsigned, unsigned);

// @ 0x10182540 forced 0,2,3,1
void TCFnewNode()
{
    tagSEHINFO *node = tls_129a8;
    if (node)
        tls_129a8 = node->next;
    else
        node = (tagSEHINFO *)getmem(8, sizeof(tagSEHINFO));
    node->next = tls_129a4;
    tls_129a4 = node;
}

// @ 0x10182510 exact
void TCFpushTry(_eh_try_info *info)
{
    TCFnewNode();
    tls_129a4->kind = TryClause;
    tls_129a4->tryInfo = info;
}

// @ 0x10182640 exact
void TCFpushCatch(tagEXCEPTINFO *info)
{
    TCFnewNode();
    tls_129a4->kind = CatchClause;
    tls_129a4->catchInfo = info;
}

// @ 0x10183e50 exact
void TCFpushFinally(_finally_info *info)
{
    TCFnewNode();
    tls_129a4->kind = FinallyClause;
    tls_129a4->finallyInfo = info;
}

// @ 0x10182cb0 exact
int TCFinClause()
{
    return tls_129a4 != 0;
}

// @ 0x10183a70 exact
_eh_try_info *TCFinTry()
{
    if (tls_129a4 && tls_129a4->kind == TryClause)
        return tls_129a4->tryInfo;
    return 0;
}

// @ 0x10183aa0 forced 0,1,3,4,2
tagEXCEPTINFO *TCFinCatch()
{
    return tls_129a4 && tls_129a4->kind == CatchClause ? tls_129a4->catchInfo : 0;
}

// @ 0x10183ad0 forced 0,1,3,4,2
_finally_info *TCFinFinally()
{
    return tls_129a4 && tls_129a4->kind == FinallyClause ? tls_129a4->finallyInfo : 0;
}

// @ 0x101f9780 open schedule: the original tests the null pointer at the head and tail of the loop; the build moves it
tagEXCEPTINFO *__fastcall TCFgetCatch(void)
{
    tagSEHINFO *p = tls_129a4;
    if (!p)
        return 0;
    do {
        if (p->kind == CatchClause)
            return p->catchInfo;
        p = p->next;
    } while (p);
    return 0;
}

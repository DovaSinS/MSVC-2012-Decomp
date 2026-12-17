// Get the enclosing catch clause.
struct tagEXCEPTINFO;
struct tagSEHINFO {
    tagSEHINFO *field_0;
    int field_4;
    tagSEHINFO *next;         // +8
};
extern __declspec(thread) tagSEHINFO *tls_129a4;

// @ 0x101f9780 open schedule: the original tests the null pointer at the head and tail of the loop; the build moves it
tagEXCEPTINFO *__fastcall TCFgetCatch(void)
{
    tagSEHINFO *p = tls_129a4;
    if (!p)
        return 0;
    do {
        if (p->field_4 == 1)
            return (tagEXCEPTINFO *)p->field_0;
        p = p->next;
    } while (p);
    return 0;
}

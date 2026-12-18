// Recording an outlined entry in the per-thread list.
struct tagSYMBOL {
    tagSYMBOL *field_0;
    tagSYMBOL *field_4;
};

extern __declspec(thread) int tls_1156c;
extern __declspec(thread) tagSYMBOL *tls_11568;

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYMBOL *__fastcall OtlMakeOutlineEntry(tagSYMBOL *a, char *b, int arg, int counter);

// @ 0x101df1f0 open regalloc: the original saves ecx in the prologue and restores it in the epilogue; the build does not preserve that caller-saved register
tagSYMBOL *__fastcall OtlRecordOutlineEntry(tagSYMBOL *a, char *b, int arg)
{
    tagSYMBOL *result = OtlMakeOutlineEntry(a, b, arg, ++tls_1156c);
    tagSYMBOL *node = (tagSYMBOL *)getmem(0, 8);
    node->field_4 = result;
    node->field_0 = tls_11568;
    tls_11568 = node;
    return result;
}

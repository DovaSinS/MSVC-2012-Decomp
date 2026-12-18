// Whether a source operand can be replaced from the parameters of the callee.
struct tagSYM;
class Tuple;

int __fastcall InlParamBasedLeafHelper(Tuple *a, Tuple *b, tagSYM **symOut, int *out);

// @ 0x100845d0 open schedule: the original places the `*symOut` test block after the shared epilogue, re-zeroes esi there and jmp-s back; this build falls through with mov eax,esi before pop edi
int __fastcall InlParamBasedSrc(Tuple *a, Tuple *b, tagSYM **symOut, int *out)
{
    int result = 0;
    *symOut = (tagSYM *)result;
    if (!InlParamBasedLeafHelper(a, b, symOut, out))
        return result;
    if (*symOut)
        result = 1;
    return result;
}

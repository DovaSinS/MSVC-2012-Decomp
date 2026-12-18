class Tuple;
Tuple *CgiGetConstArg(Tuple *call, Tuple *arg);

// 1 when one of these arguments is a constant.
// @ 0x1014d010 exact
int CgiHasAnyConstantArg(Tuple *call, int count, Tuple **const args)
{
    for (int i = 0; i < count; i++)
        if (CgiGetConstArg(call, args[i]))
            return 1;
    return 0;
}

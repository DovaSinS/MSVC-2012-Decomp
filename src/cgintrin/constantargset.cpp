class Tuple;
Tuple *CgiGetConstArg(Tuple *call, Tuple *arg);

// 1 when all of these arguments are constants.
// @ 0x10150cf0 exact
int CgiHasConstantArgSet(Tuple *call, int count, Tuple **const args)
{
    for (int i = 0; i < count; i++)
        if (!CgiGetConstArg(call, args[i]))
            return 0;
    return 1;
}

enum tagCILCHECK { CILCHECK_0, CILCHECK_1, CILCHECK_2, CILCHECK_3 };

// Recognizes -f, -il and -ltc at one place of a command line.
// @ 0x1012e440 forced 0,1,4,7,11,12,2,3,5,6,8,9,10
tagCILCHECK CilCheckFlag(unsigned index, char **arguments)
{
    char *flag = arguments[index];
    if (flag[0] == '-') {
        if (flag[1] == 'f' && flag[2] == 0)
            return CILCHECK_1;
        if (flag[1] == 'i' && flag[2] == 'l')
            return flag[3] == 0 ? CILCHECK_3 : CILCHECK_2;
        if (flag[1] == 'l' && flag[2] == 't' && flag[3] == 'c')
            return CILCHECK_2;
    }
    return CILCHECK_0;
}

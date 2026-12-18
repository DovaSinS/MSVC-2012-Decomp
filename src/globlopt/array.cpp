// Adding a symbol to an array, keeping it unique and bounded.
struct tagSYM;

// @ 0x1019cba0 forced 0,1,2,3,5,6,7,4
int LoptAddToArrayIfNotThere(tagSYM *sym, tagSYM **array, int *count, int limit)
{
    int n = *count;
    for (int i = 0; i < n; ++i) {
        if (array[i] == sym)
            return 1;   // already present: just as good as adding it
    }
    if (n == 16)
        return 0;
    array[n] = sym;
    *count = n + 1;
    return 1;
}

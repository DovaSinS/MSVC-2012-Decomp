#include <stdlib.h>
#include <string.h>
struct tagRECYCLEDATA {
    int count;
    void *items[5];
};
extern tagRECYCLEDATA RecycleData[9];

// Frees the objects kept for reuse, nine kinds with up to five of each.
// @ 0x100f2110 exact
void FreeAllRecycledObjects()
{
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < RecycleData[i].count; j++)
            free(RecycleData[i].items[j]);
    memset(RecycleData, 0, sizeof(RecycleData));
}

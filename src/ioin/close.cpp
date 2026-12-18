extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *p);
struct tagILMAP {
    char *cur;
    char *start;
    int size;
};

// Unmaps an IL file and clears the reader.
// @ 0x100faf00 exact
void ilmap_close(tagILMAP *map)
{
    if (map->size)
        UnmapViewOfFile(map->start);
    map->cur = 0;
    map->start = 0;
    map->size = 0;
}

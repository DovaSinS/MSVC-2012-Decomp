char *getmem(unsigned pool, unsigned size);

// Memory for the object file writer, from pool 10.
// @ 0x10128430 exact
void *coff_memallo(unsigned size)
{
    return getmem(10, size);
}

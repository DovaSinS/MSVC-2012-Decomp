void IfilePutNbytes(const char *p, unsigned n, int file);

// Writes metadata bytes to the object file (file 0) and says how many.
// @ 0x101b23f0 exact
unsigned long CoffWriteMeta(unsigned char *p, unsigned long n)
{
    IfilePutNbytes((const char *)p, n, 0);
    return n;
}

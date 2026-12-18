struct comment {
    comment *next;
};
extern comment *g_103e72b8;
extern void (*g_103e7308)(comment *);

// Writes the linker comments. The list is kept until the last call.
// @ 0x101005d0 exact
void obj_comments(int last)
{
    for (comment *c = g_103e72b8; c; c = c->next)
        g_103e7308(c);
    g_103e72b8 = last ? 0 : g_103e72b8;
}

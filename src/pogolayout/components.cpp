// Operations on the ordered list of components.
#include "pogolayout.h"

// Insert a component after a frontier component `after` in the list rooted at `root`.
// @ 0x10212840 open frame: the original branches on the fourth (flag) argument first; the build branches on `after`
tagPOGOCOMP *__fastcall PogoLayoutInsertComponent(tagPOGOCOMP *root, tagPOGOCOMP *after, tagPOGOCOMP *comp, int)
{
    tagPOGOCOMP *next;
    if (!after || after == (tagPOGOCOMP *)root) {
        root->prev = after;
        next = after ? after->next : 0;
        root->next = next;
        if (after)
            after->next = root;
        next = root->next;
        if (next)
            next->prev = root;
    } else if (!comp->prev) {
        comp->prev = root;
        root->next = comp;
    } else {
        root->next = comp;
        next = comp->prev;
        root->prev = next;
        comp->prev = root;
        if (next)
            next->next = root;
    }
    return (tagPOGOCOMP *)root;
}

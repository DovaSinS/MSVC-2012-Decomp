// Whether a definition of num intervenes between two tups in the same block.
struct tagNCOLBLOCKDATA;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

extern __declspec(thread) tagNCOLBLOCKDATA **tls_f650;

// @ 0x100ca070 open layout: the range check's branches are inverted (the build tests num<b first and needs an extra jmp) and the return-0 block is placed differently; the loop and TLS access match
int NColInterveningDef(unsigned a, unsigned b, tagNCOLTUPNUMLIST *list)
{
    tagNCOLBLOCKDATA *block = tls_f650[b];
    if (!list)
        return 0;
    for (; list; list = list->next) {
        unsigned num = list->num;
        if (num == a)
            return 0;
        if (tls_f650[num] == block) {
            if (num >= b) {
                if (a < b)
                    return 0;
                if (a >= num)
                    return 0;
            } else {
                if (a < num)
                    return 1;
                if (a < b)
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}

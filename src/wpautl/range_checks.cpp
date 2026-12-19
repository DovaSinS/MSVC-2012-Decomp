struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    char field_4[0x25];
    unsigned char flags;
};
int WpaRangeInRange(tagWPARANGEDESC *, tagWPARANGEDESC *);

// @ 0x1012df50 open 97% frame: rotates the outer loop and delays saving edi until after the first target test
void WpaCheckRangesInRange(tagWPARANGEDESC *ranges, tagWPARANGEDESC *targets)
{
    for (tagWPARANGEDESC *target = targets; target; target = target->next) {
        for (tagWPARANGEDESC *range = ranges; range; range = range->next) {
            if ((range->flags & 1) == ((range->flags >> 1) & 1)) {
                target->flags &= ~3;
            } else {
                int result = WpaRangeInRange(range, target);
                if (result == 1)
                    target->flags &= ~2;
                else if (result == 0)
                    target->flags &= ~1;
            }
        }
    }
}

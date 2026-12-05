/* LEVEL_02:0x015540. Rebases a run of nonzero offsets and returns their count.
 * The local GNU replay produced 80 bytes and matched 14 of 20 word positions.
 * The first differing word is at +0x24. The two arms inside the loop occur
 * in the opposite order. Reopen with evidence for the original branch layout.
 */
extern unsigned int D_0021BD54;

unsigned int func_015540(unsigned int *entries, unsigned int count)
{
    unsigned int i;
    unsigned int value;
    int more;

    for (i = 0; i < count; ++i) {
        value = *entries;
        if (value != 0) {
            more = 1;
            *entries = D_0021BD54 + value;
        } else {
            more = 0;
        }
        ++entries;
        if (!more) {
            break;
        }
    }
    return i;
}

/* USA LEVEL_03.REL [0x1A5B88, 0x1A5BE8). The pinned compiler links
 * 92 of 96 bytes with 12 differing words from +0x18. The two calls
 * share an implementation tail in the candidate. Retry with evidence
 * for the retail state-transition branch and call layout.
 */

extern void func_1A4B98(void *object, int mode);

void func_1A5B88(void *object)
{
    unsigned char *item = object;
    unsigned char mode = item[0x45];

    if (mode == 7)
        return;
    if (mode == 1 || mode == 9) {
        func_1A4B98(object, 1);
        item[0x46] = 0;
    } else {
        func_1A4B98(object, 8);
        item[0x46] = 0;
    }
}

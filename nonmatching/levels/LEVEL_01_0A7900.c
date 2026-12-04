/* Map a slot and its variant to an index in the 4 KiB buffer array.
 *
 * Under pinned GNU EE -O2 -G0, the compiled body is 200 bytes against
 * 204 retail bytes at all fifteen USA placements. All tables match.
 * Eight code words differ, first at
 * +0x70. Reopen when the slot-7 failure path can share the retail return
 * without folding its in-range variant selection into a conditional move.
 */
int func_0A7900(unsigned int slot, int variant)
{
    int index = 0;

    switch (slot) {
    case 1:
        index = 0;
        break;
    case 2:
        index = 1;
        if (variant != 0) {
            if (variant == 1)
                index = 2;
        }
        break;
    case 3:
        index = 3;
        break;
    case 4:
        index = 4;
        break;
    case 5:
        index = 5;
        break;
    case 6:
        index = 6;
        break;
    case 7:
        if (variant == 1) {
            index = 9;
        } else if (variant != 0) {
            if (variant != 2)
                return index;
            index = 8;
        } else {
            index = 7;
        }
        break;
    case 8:
        index = 10;
        break;
    case 9:
        if (variant != 0) {
            if (variant == 1)
                index = 12;
        } else {
            index = 11;
        }
        break;
    case 10:
        index = 13;
        break;
    }
    return index;
}

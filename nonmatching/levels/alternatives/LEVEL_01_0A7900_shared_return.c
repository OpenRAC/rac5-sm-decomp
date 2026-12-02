/* A shared-return expression of the slot variant selection.
 *
 * Under pinned GNU EE -O2 -G0, the USA LEVEL_01 placement links a
 * 196-byte body against 204 retail bytes. First difference at +0x08, with
 * 29 different code words
 * and three different case targets. See the main attempt for the
 * returning guard that preserves the table layout.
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
        if (variant == 1)
            index = 9;
        else if (variant == 0)
            index = 7;
        else if (variant == 2)
            index = 8;
        break;
    case 8:
        index = 10;
        break;
    case 9:
        if (variant == 0)
            index = 11;
        else if (variant == 1)
            index = 12;
        break;
    case 10:
        index = 13;
        break;
    }
    return index;
}

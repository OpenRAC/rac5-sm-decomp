/* RAC5 role
 * Symbol: func_0881C8
 * Name: GetBufferIndex
 * Kind: inferred
 * Subsystem: Memory buffers
 * Confidence: medium
 * Behavior: Maps a slot (1 to 10) and its variant to an index of the 4 KiB
 *   buffer array; 0 when unknown.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0881C8, LEVEL_21.REL + 0x0881C8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0881C8 */
int func_0881C8(int slot, unsigned int variant)
{
    int index = 0;

    switch (slot) {
    case 1:
        index = 0;
        break;
    case 2:
        index = 1;
        if (variant != 0) {
            if (variant == 1) {
                index = 2;
            }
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
        switch (variant) {
        case 1:
            index = 9;
            break;
        case 2:
            index = 8;
            break;
        case 0:
            index = 7;
            break;
        }
        break;
    case 8:
        index = 10;
        break;
    case 9:
        switch (variant) {
        case 1:
            index = 12;
            break;
        case 0:
            index = 11;
            break;
        }
        break;
    case 10:
        index = 13;
        break;
    }
    return index;
}

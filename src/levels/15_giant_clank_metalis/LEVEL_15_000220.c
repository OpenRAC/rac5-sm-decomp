/* RAC5 role
 * Symbol: func_000220
 * Name: GetSlotGroup
 * Kind: inferred
 * Subsystem: Table lookup
 * Confidence: medium
 * Behavior: Maps a slot number (0 to 5) to its group number; 0xFFFF when out
 *   of range.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x000220, LEVEL_21.REL + 0x000220; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x000220 */
int func_000220(unsigned int slot)
{
    int group = 0xFFFF;

    switch (slot) {
    case 1:
        group = 0;
        break;
    case 0:
        group = 1;
        break;
    case 2:
    case 3:
        group = 2;
        break;
    case 4:
    case 5:
        group = 3;
        break;
    }
    return group;
}

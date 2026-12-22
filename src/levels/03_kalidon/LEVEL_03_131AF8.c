/* RAC5 role
 * Symbol: func_131AF8
 * Name: HasEnoughCardSpace
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns whether the memory card can take a save file. Returns 1
 *   when no card record exists. Returns 0 while one of the two sizes is
 *   unknown or no card is present, 1 when func_1311C8 returns nonzero, and
 *   otherwise whether the free size is at least the needed size.
 * Evidence: The two sizes are the words at 0xA4 and 0xA8 of the record
 *   D_0021F6CC, with 0xFFFFFFFF for unknown. func_131288 returns bit 6 of the
 *   status word and func_1311C8 bit 14. That the first size is the free space
 *   is inferred from the comparison.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x131AF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x131AF8 */
extern char *D_0021F6CC;
extern int func_131288(int a);
extern int func_1311C8(int);

int func_131AF8(void)
{
    if (D_0021F6CC == 0) {
        return 1;
    }
    if (*(unsigned int *)(D_0021F6CC + 0xA4) == 0xFFFFFFFF) {
        return 0;
    }
    if (*(unsigned int *)(D_0021F6CC + 0xA8) == 0xFFFFFFFF) {
        return 0;
    }
    if (func_131288(1) == 0) {
        return 0;
    }
    if (func_1311C8(1) != 0) {
        return 1;
    }
    return *(unsigned int *)(D_0021F6CC + 0xA4) >= *(unsigned int *)(D_0021F6CC + 0xA8);
}

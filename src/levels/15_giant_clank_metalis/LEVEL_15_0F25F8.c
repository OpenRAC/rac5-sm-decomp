/* RAC5 role
 * Symbol: func_0F25F8
 * Name: HasEnoughCardSpace
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns whether the memory card can take a save file. Returns 1
 *   when no card record exists. Returns 0 while one of the two sizes is
 *   unknown or no card is present, 1 when func_0F1CC8 returns nonzero, and
 *   otherwise whether the free size is at least the needed size.
 * Evidence: The two sizes are the words at 0xA4 and 0xA8 of the record
 *   D_0015B9AC, with 0xFFFFFFFF for unknown. func_0F1D88 returns bit 6 of the
 *   status word and func_0F1CC8 bit 14. That the first size is the free space
 *   is inferred from the comparison.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F25F8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0F25F8 */
extern char *D_0015B9AC;
extern int func_0F1D88(int a);
extern int func_0F1CC8(int);

int func_0F25F8(void)
{
    if (D_0015B9AC == 0) {
        return 1;
    }
    if (*(unsigned int *)(D_0015B9AC + 0xA4) == 0xFFFFFFFF) {
        return 0;
    }
    if (*(unsigned int *)(D_0015B9AC + 0xA8) == 0xFFFFFFFF) {
        return 0;
    }
    if (func_0F1D88(1) == 0) {
        return 0;
    }
    if (func_0F1CC8(1) != 0) {
        return 1;
    }
    return *(unsigned int *)(D_0015B9AC + 0xA4) >= *(unsigned int *)(D_0015B9AC + 0xA8);
}

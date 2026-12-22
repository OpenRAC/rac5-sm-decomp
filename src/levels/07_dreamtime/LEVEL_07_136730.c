/* RAC5 role
 * Symbol: func_136730
 * Name: HasEnoughCardSpace
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns whether the memory card can take a save file. Returns 1
 *   when no card record exists. Returns 0 while one of the two sizes is
 *   unknown or no card is present, 1 when func_135E00 returns nonzero, and
 *   otherwise whether the free size is at least the needed size.
 * Evidence: The two sizes are the words at 0xA4 and 0xA8 of the record
 *   D_0021B34C, with 0xFFFFFFFF for unknown. func_135EC0 returns bit 6 of the
 *   status word and func_135E00 bit 14. That the first size is the free space
 *   is inferred from the comparison.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x136730; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x136730 */
extern char *D_0021B34C;
extern int func_135EC0(int a);
extern int func_135E00(int);

int func_136730(void)
{
    if (D_0021B34C == 0) {
        return 1;
    }
    if (*(unsigned int *)(D_0021B34C + 0xA4) == 0xFFFFFFFF) {
        return 0;
    }
    if (*(unsigned int *)(D_0021B34C + 0xA8) == 0xFFFFFFFF) {
        return 0;
    }
    if (func_135EC0(1) == 0) {
        return 0;
    }
    if (func_135E00(1) != 0) {
        return 1;
    }
    return *(unsigned int *)(D_0021B34C + 0xA4) >= *(unsigned int *)(D_0021B34C + 0xA8);
}

/* RAC5 role
 * Symbol: func_1315B0
 * Name: HasEnoughCardSpace
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns whether the memory card can take a save file. Returns 1
 *   when no card record exists. Returns 0 while one of the two sizes is
 *   unknown or no card is present, 1 when func_130C60 returns nonzero, and
 *   otherwise whether the free size is at least the needed size.
 * Evidence: The two sizes are the words at 0xA4 and 0xA8 of the record
 *   D_0020FCAC, with 0xFFFFFFFF for unknown. func_130D20 returns bit 6 of the
 *   status word and func_130C60 bit 14. That the first size is the free space
 *   is inferred from the comparison.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1315B0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1315B0 */
extern char *D_0020FCAC;
extern int func_130D20(int a);
extern int func_130C60(int);

int func_1315B0(void)
{
    if (D_0020FCAC == 0) {
        return 1;
    }
    if (*(unsigned int *)(D_0020FCAC + 0xA4) == 0xFFFFFFFF) {
        return 0;
    }
    if (*(unsigned int *)(D_0020FCAC + 0xA8) == 0xFFFFFFFF) {
        return 0;
    }
    if (func_130D20(1) == 0) {
        return 0;
    }
    if (func_130C60(1) != 0) {
        return 1;
    }
    return *(unsigned int *)(D_0020FCAC + 0xA4) >= *(unsigned int *)(D_0020FCAC + 0xA8);
}

/* RAC5 role
 * Symbol: func_144C68
 * Name: HasEnoughCardSpace
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns whether the memory card can take a save file. Returns 1
 *   when no card record exists. Returns 0 while one of the two sizes is
 *   unknown or no card is present, 1 when func_144338 returns nonzero, and
 *   otherwise whether the free size is at least the needed size.
 * Evidence: The two sizes are the words at 0xA4 and 0xA8 of the record
 *   D_0024FF0C, with 0xFFFFFFFF for unknown. func_1443F8 returns bit 6 of the
 *   status word and func_144338 bit 14. That the first size is the free space
 *   is inferred from the comparison.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x144C68; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x144C68 */
extern char *D_0024FF0C;
extern int func_1443F8(int a);
extern int func_144338(int);

int func_144C68(void)
{
    if (D_0024FF0C == 0) {
        return 1;
    }
    if (*(unsigned int *)(D_0024FF0C + 0xA4) == 0xFFFFFFFF) {
        return 0;
    }
    if (*(unsigned int *)(D_0024FF0C + 0xA8) == 0xFFFFFFFF) {
        return 0;
    }
    if (func_1443F8(1) == 0) {
        return 0;
    }
    if (func_144338(1) != 0) {
        return 1;
    }
    return *(unsigned int *)(D_0024FF0C + 0xA4) >= *(unsigned int *)(D_0024FF0C + 0xA8);
}

/* RAC5 role
 * Symbol: func_144338
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_1443F8 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0024FF0C and
 *   func_1443F8 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x144338; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x144338 */
extern int func_1443F8(int);
extern char *D_0024FF0C;

unsigned int func_144338(int unused)
{
    if (func_1443F8(0) == 0) return 0;
    return (*(int *)(D_0024FF0C + 0x94) >> 14) & 1;
}

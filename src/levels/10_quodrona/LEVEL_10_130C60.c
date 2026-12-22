/* RAC5 role
 * Symbol: func_130C60
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_130D20 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0020FCAC and
 *   func_130D20 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x130C60; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x130C60 */
extern int func_130D20(int);
extern char *D_0020FCAC;

unsigned int func_130C60(int unused)
{
    if (func_130D20(0) == 0) return 0;
    return (*(int *)(D_0020FCAC + 0x94) >> 14) & 1;
}

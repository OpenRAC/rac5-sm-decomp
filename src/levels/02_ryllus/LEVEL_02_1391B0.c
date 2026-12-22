/* RAC5 role
 * Symbol: func_1391B0
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_139270 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0021C00C and
 *   func_139270 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1391B0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1391B0 */
extern int func_139270(int);
extern char *D_0021C00C;

unsigned int func_1391B0(int unused)
{
    if (func_139270(0) == 0) return 0;
    return (*(int *)(D_0021C00C + 0x94) >> 14) & 1;
}

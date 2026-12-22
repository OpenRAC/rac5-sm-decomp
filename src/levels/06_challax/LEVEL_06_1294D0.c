/* RAC5 role
 * Symbol: func_1294D0
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_129590 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001F5C4C and
 *   func_129590 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1294D0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1294D0 */
extern int func_129590(int);
extern char *D_001F5C4C;

unsigned int func_1294D0(int unused)
{
    if (func_129590(0) == 0) return 0;
    return (*(int *)(D_001F5C4C + 0x94) >> 14) & 1;
}

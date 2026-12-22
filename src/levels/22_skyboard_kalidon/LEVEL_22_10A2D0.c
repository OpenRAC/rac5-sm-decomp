/* RAC5 role
 * Symbol: func_10A2D0
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_10A390 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0016602C and
 *   func_10A390 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10A2D0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10A2D0 */
extern int func_10A390(int);
extern char *D_0016602C;

unsigned int func_10A2D0(int unused)
{
    if (func_10A390(0) == 0) return 0;
    return (*(int *)(D_0016602C + 0x94) >> 14) & 1;
}

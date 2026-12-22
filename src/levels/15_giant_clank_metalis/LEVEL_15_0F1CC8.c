/* RAC5 role
 * Symbol: func_0F1CC8
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_0F1D88 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0015B9AC and
 *   func_0F1D88 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F1CC8, LEVEL_21.REL + 0x0F1CC8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F1CC8 */
extern int func_0F1D88(int);
extern char *D_0015B9AC;

unsigned int func_0F1CC8(int unused)
{
    if (func_0F1D88(0) == 0) return 0;
    return (*(int *)(D_0015B9AC + 0x94) >> 14) & 1;
}

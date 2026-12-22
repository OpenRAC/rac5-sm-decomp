/* RAC5 role
 * Symbol: func_124578
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_124638 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001DA44C and
 *   func_124638 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x124578; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x124578 */
extern int func_124638(int);
extern char *D_001DA44C;

unsigned int func_124578(int unused)
{
    if (func_124638(0) == 0) return 0;
    return (*(int *)(D_001DA44C + 0x94) >> 14) & 1;
}

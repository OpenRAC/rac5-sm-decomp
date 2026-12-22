/* RAC5 role
 * Symbol: func_12BD98
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_12BE58 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001F0B4C and
 *   func_12BE58 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x12BD98; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x12BD98 */
extern int func_12BE58(int);
extern char *D_001F0B4C;

unsigned int func_12BD98(int unused)
{
    if (func_12BE58(0) == 0) return 0;
    return (*(int *)(D_001F0B4C + 0x94) >> 14) & 1;
}

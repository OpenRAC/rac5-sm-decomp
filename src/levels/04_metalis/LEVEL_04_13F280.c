/* RAC5 role
 * Symbol: func_13F280
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_13F340 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0022046C and
 *   func_13F340 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x13F280; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x13F280 */
extern int func_13F340(int);
extern char *D_0022046C;

unsigned int func_13F280(int unused)
{
    if (func_13F340(0) == 0) return 0;
    return (*(int *)(D_0022046C + 0x94) >> 14) & 1;
}

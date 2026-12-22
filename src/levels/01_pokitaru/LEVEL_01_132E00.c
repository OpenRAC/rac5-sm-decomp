/* RAC5 role
 * Symbol: func_132E00
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_132EC0 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0020704C and
 *   func_132EC0 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x132E00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x132E00 */
extern int func_132EC0(int);
extern char *D_0020704C;

unsigned int func_132E00(int unused)
{
    if (func_132EC0(0) == 0) return 0;
    return (*(int *)(D_0020704C + 0x94) >> 14) & 1;
}

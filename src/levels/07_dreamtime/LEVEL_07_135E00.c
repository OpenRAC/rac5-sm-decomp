/* RAC5 role
 * Symbol: func_135E00
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_135EC0 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0021B34C and
 *   func_135EC0 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x135E00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x135E00 */
extern int func_135EC0(int);
extern char *D_0021B34C;

unsigned int func_135E00(int unused)
{
    if (func_135EC0(0) == 0) return 0;
    return (*(int *)(D_0021B34C + 0x94) >> 14) & 1;
}

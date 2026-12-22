/* RAC5 role
 * Symbol: func_12E778
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_12E838 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001F60CC and
 *   func_12E838 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12E778; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12E778 */
extern int func_12E838(int);
extern char *D_001F60CC;

unsigned int func_12E778(int unused)
{
    if (func_12E838(0) == 0) return 0;
    return (*(int *)(D_001F60CC + 0x94) >> 14) & 1;
}

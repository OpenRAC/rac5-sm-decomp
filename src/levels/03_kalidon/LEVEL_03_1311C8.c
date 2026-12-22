/* RAC5 role
 * Symbol: func_1311C8
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_131288 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_0021F6CC and
 *   func_131288 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1311C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1311C8 */
extern int func_131288(int);
extern char *D_0021F6CC;

unsigned int func_1311C8(int unused)
{
    if (func_131288(0) == 0) return 0;
    return (*(int *)(D_0021F6CC + 0x94) >> 14) & 1;
}

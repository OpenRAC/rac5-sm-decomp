/* RAC5 role
 * Symbol: func_128900
 * Name: IsCardSlotFlagSet
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns bit 14 of the memory card status word, or 0 when
 *   func_1289C0 reports no card for slot 0. The argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001D7CCC and
 *   func_1289C0 returns bit 6 of the same word. The menu of the memory card
 *   tests the result before it opens a page. The name of the bit is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x128900; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x128900 */
extern int func_1289C0(int);
extern char *D_001D7CCC;

unsigned int func_128900(int unused)
{
    if (func_1289C0(0) == 0) return 0;
    return (*(int *)(D_001D7CCC + 0x94) >> 14) & 1;
}

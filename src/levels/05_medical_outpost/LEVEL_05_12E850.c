/* RAC5 role
 * Symbol: func_12E850
 * Name: IsCardSlotFormatted
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns the inverted bit 15 of the memory card status word. The
 *   argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001F60CC. The menu of
 *   the memory card passes slot 0 and chooses its next page from the result.
 *   The name of the bit is read from the page that is opened; it is not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12E850; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12E850 */
extern char *D_001F60CC;

int func_12E850(int unused)
{
    return ((*(int *)(D_001F60CC + 0x94) >> 15) ^ 1) & 1;
}

/* RAC5 role
 * Symbol: func_10FCD0
 * Name: IsCardSlotFormatted
 * Kind: inferred
 * Subsystem: Memory card / Status
 * Confidence: medium
 * Behavior: Returns the inverted bit 15 of the memory card status word. The
 *   argument is not read.
 * Evidence: The status word is at 0x94 of the record D_001B4B5C. The menu of
 *   the memory card passes slot 0 and chooses its next page from the result.
 *   The name of the bit is read from the page that is opened; it is not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x10FCD0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x10FCD0 */
extern char *D_001B4B5C;

int func_10FCD0(int unused)
{
    return ((*(int *)(D_001B4B5C + 0x94) >> 15) ^ 1) & 1;
}

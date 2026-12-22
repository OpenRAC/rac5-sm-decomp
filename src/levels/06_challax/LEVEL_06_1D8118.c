/* RAC5 role
 * Symbol: func_1D8118
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_0FDEE8 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_0FDEE8 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1D8118; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1D8118 */
extern int func_0FDEE8(void *, int);

int func_1D8118(void *item)
{
    return func_0FDEE8(item, 2);
}

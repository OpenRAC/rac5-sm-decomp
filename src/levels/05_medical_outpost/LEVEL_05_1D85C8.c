/* RAC5 role
 * Symbol: func_1D85C8
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_102508 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_102508 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1D85C8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1D85C8 */
extern int func_102508(void *, int);

int func_1D85C8(void *item)
{
    return func_102508(item, 2);
}

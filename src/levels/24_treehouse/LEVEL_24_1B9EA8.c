/* RAC5 role
 * Symbol: func_1B9EA8
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_0FCA38 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_0FCA38 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1B9EA8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1B9EA8 */
extern int func_0FCA38(void *, int);

int func_1B9EA8(void *item)
{
    return func_0FCA38(item, 2);
}

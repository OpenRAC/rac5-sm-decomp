/* RAC5 role
 * Symbol: func_13ECD8
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_0D0500 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_0D0500 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13ECD8, LEVEL_21.REL + 0x13ECD8; 14
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13ECD8 */
extern int func_0D0500(void *, int);

int func_13ECD8(void *item)
{
    return func_0D0500(item, 2);
}

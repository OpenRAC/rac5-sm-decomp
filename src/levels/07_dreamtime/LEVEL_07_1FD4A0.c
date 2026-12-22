/* RAC5 role
 * Symbol: func_1FD4A0
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_106848 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_106848 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1FD4A0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1FD4A0 */
extern int func_106848(void *, int);

int func_1FD4A0(void *item)
{
    return func_106848(item, 2);
}

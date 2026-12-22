/* RAC5 role
 * Symbol: func_1FDE68
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_10AFD8 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_10AFD8 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1FDE68; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1FDE68 */
extern int func_10AFD8(void *, int);

int func_1FDE68(void *item)
{
    return func_10AFD8(item, 2);
}

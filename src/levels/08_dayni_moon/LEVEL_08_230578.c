/* RAC5 role
 * Symbol: func_230578
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_115AB0 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_115AB0 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x230578; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x230578 */
extern int func_115AB0(void *, int);

int func_230578(void *item)
{
    return func_115AB0(item, 2);
}

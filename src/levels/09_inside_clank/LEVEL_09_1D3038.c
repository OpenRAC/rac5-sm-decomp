/* RAC5 role
 * Symbol: func_1D3038
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_100D08 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_100D08 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1D3038; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1D3038 */
extern int func_100D08(void *, int);

int func_1D3038(void *item)
{
    return func_100D08(item, 2);
}

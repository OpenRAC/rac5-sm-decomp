/* RAC5 role
 * Symbol: func_201860
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_1036C0 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_1036C0 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x201860; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x201860 */
extern int func_1036C0(void *, int);

int func_201860(void *item)
{
    return func_1036C0(item, 2);
}

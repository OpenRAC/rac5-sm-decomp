/* RAC5 role
 * Symbol: func_202390
 * Name: ReserveTrailElements
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Asks func_110F60 for output space for the given number of
 *   elements with two points each and returns the address or 0.
 * Evidence: func_110F60 multiplies count, size and 6 and returns the current
 *   output address when enough space is left. The trail drawing passes 2 and
 *   does nothing when the result is 0. The unit of the size is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x202390; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x202390 */
extern int func_110F60(void *, int);

int func_202390(void *item)
{
    return func_110F60(item, 2);
}

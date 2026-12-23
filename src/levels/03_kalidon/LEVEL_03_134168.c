/* RAC5 role
 * Symbol: func_134168
 * Name: FindNoPathPoint
 * Kind: descriptive
 * Subsystem: Skyboard / Paths
 * Confidence: high
 * Behavior: Finds nothing: it returns 0 and leaves the point, the index and
 *   the distance along the path alone.
 * Evidence: The body is only the return of 0. LEVEL_03:0x1C1F80, the
 *   steering of an object that rides along a path, asks it for the point 10
 *   units ahead and stops when the result is 0. The race code is not part of
 *   this module.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x134168; 514 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x134168 */
int func_134168(float first, void *second, void *third, void *fourth, void *fifth, int sixth)
{
    return 0;
}

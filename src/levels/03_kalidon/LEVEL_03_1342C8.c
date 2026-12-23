/* RAC5 role
 * Symbol: func_1342C8
 * Name: GetNoRaceProgress
 * Kind: descriptive
 * Subsystem: Skyboard / Paths
 * Confidence: high
 * Behavior: Returns 0. The race and the number of the racer are not read.
 * Evidence: The body is only the return of 0. LEVEL_03:0x1C1F80, the
 *   steering of an object that rides along a path, stores the result as the
 *   progress of the racer and of his rival. The race code is not part of this
 *   module.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1342C8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1342C8 */
float func_1342C8(void *first, int second)
{
    return 0.0f;
}

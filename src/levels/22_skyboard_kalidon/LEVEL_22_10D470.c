/* RAC5 role
 * Symbol: func_10D470
 * Name: StartNoStrikeEffect
 * Kind: descriptive
 * Subsystem: Player armor / Empty hooks
 * Confidence: high
 * Behavior: Starts nothing and returns a null pointer. The size, the life,
 *   the owner, the point, the direction and the tag are not read.
 * Evidence: The body is only the return of 0. LEVEL_22:0x139748, the
 *   per-frame update of the melee object, calls it with 0.4 and 30.0 for one
 *   of the armor sets. The skyboard module leaves the effect out.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10D470; 514 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10D470 */
void *func_10D470(float first, float second, void *third, void *fourth, void *fifth, int sixth)
{
    return 0;
}

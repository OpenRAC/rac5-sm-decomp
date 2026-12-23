/* RAC5 role
 * Symbol: func_1258D0
 * Name: StartNoMover
 * Kind: descriptive
 * Subsystem: Player armor / Empty hooks
 * Confidence: high
 * Behavior: Starts nothing and returns 0. The point, the direction, the mode
 *   and the time are not read.
 * Evidence: The body is only the return of 0. LEVEL_16:0x181928, the ground
 *   strike of a melee object, calls it for one of the armor sets with a point
 *   above the ground and the forward axis of the player. The multiplayer
 *   modules leave the effect out.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1258D0, LEVEL_17.REL + 0x125308,
 *   LEVEL_18.REL + 0x124980 and 1 more placements of this source; 514 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x1258D0 */
int func_1258D0(void *first, void *second, int third, int fourth)
{
    return 0;
}

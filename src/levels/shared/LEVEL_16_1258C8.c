/* RAC5 role
 * Symbol: func_1258C8
 * Name: StartNoBolt
 * Kind: descriptive
 * Subsystem: Player armor / Empty hooks
 * Confidence: high
 * Behavior: Starts nothing and returns 0. The owner, the two vectors, the
 *   target, the link, the timer and the size are not read.
 * Evidence: The body is only the return of 0. LEVEL_16:0x181928, the ground
 *   strike of a melee object, and LEVEL_16:0x1806F8, its per-frame update,
 *   call it for the electric armor with these arguments. The multiplayer
 *   modules leave the bolts out.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1258C8, LEVEL_17.REL + 0x125300,
 *   LEVEL_18.REL + 0x124978 and 1 more placements of this source; 514 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x1258C8 */
int func_1258C8(void *first, void *second, void *third, void *fourth, int fifth, float sixth, float seventh)
{
    return 0;
}

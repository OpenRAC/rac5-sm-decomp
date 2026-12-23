/* RAC5 role
 * Symbol: func_1259C8
 * Name: StartNoGroundEffect
 * Kind: descriptive
 * Subsystem: Player armor / Empty hooks
 * Confidence: high
 * Behavior: Starts nothing and returns 0. The owner, the matrix, the target
 *   and the duration are not read.
 * Evidence: The body is only the return of 0. LEVEL_16:0x181928, the ground
 *   strike of a melee object, calls it for one of the armor sets with a frame
 *   on the ground. The multiplayer modules leave the effect out.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1259C8, LEVEL_17.REL + 0x125418,
 *   LEVEL_18.REL + 0x124A68 and 1 more placements of this source; 514 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x1259C8 */
int func_1259C8(void *first, void *second, void *third, float fourth)
{
    return 0;
}

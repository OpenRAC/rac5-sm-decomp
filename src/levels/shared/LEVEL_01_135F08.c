/* RAC5 role
 * Symbol: func_135F08
 * Name: GetNoAnimationStep
 * Kind: inferred
 * Subsystem: Animation / Stubs
 * Confidence: low
 * Behavior: Returns 0. The argument, an animated object in the known call,
 *   is not read.
 * Evidence: LEVEL_20:0x042BA8 passes an object and compares the result with
 *   a frame time. The functions around it are empty as well, so this is an
 *   unused hook in the levels that have it.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x135F08, LEVEL_03.REL + 0x1342C8,
 *   LEVEL_06.REL + 0x12C550 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x135F08 */
float func_135F08(void *object)
{
    return 0.0f;
}

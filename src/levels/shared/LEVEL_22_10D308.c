/* RAC5 role
 * Symbol: func_10D308
 * Name: UnusedEffectQuery
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: low
 * Behavior: Returns 0 without reading its arguments. Its callers pass an
 *   effect or scene record and a time, and take 0 as "nothing is there".
 * Evidence: The body returns the constant at all 14 placements. LEVEL_01
 *   func_05DC68 and func_05FC00 test the result, LEVEL_22 func_13BEE0 stores
 *   it as an object pointer. What it looked up in other builds is not known.
 * Scope: SCUS_976.15, 14 USA level placements of this source
 */

/* Returns 0 without reading its arguments. */
int func_10D308(int a0, float f)
{
    return 0;
}

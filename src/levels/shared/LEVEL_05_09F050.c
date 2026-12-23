/* RAC5 role
 * Symbol: func_09F050
 * Name: UnusedStateHook
 * Kind: descriptive
 * Subsystem: Rendering
 * Confidence: low
 * Behavior: Does nothing in this release. The drawing routines call it with
 *   the constants 0, 0, 1, 0 and ignore its return.
 * Evidence: The body is a return at all 20 placements. LEVEL_05 func_0326C8,
 *   func_067DE8, func_07C408, func_081460 and func_0CF5A8 pass the four
 *   constants; what the function did in other builds is not known.
 * Scope: SCUS_976.15, 20 USA level placements of this source
 */

/* LEVEL_05:0x09F050 -- does nothing; its callers pass 4 arguments. */
void func_09F050(int arg0, int arg1, int arg2, int arg3)
{
}

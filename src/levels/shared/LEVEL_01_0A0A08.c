/* RAC5 role
 * Symbol: func_0A0A08
 * Name: IgnoreIntegerArgument
 * Kind: descriptive
 * Subsystem: Rendering / Empty state hooks
 * Confidence: medium
 * Behavior: Does nothing. The one number it receives is not read.
 * Evidence: The body is only the return. The model queue LEVEL_01:0x07ED68
 *   and the water surface of LEVEL_16:0x17DD68 call such functions with a
 *   color between calls that set render states. The state that each one stood
 *   for is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A0A08, LEVEL_01.REL + 0x0A0A10,
 *   LEVEL_01.REL + 0x0A0A68 and 86 more placements of this source; 4548
 *   complete USA placements share this behavior
 */

/* LEVEL_01.REL:0x0A0A08 */
void func_0A0A08(int arg0)
{
}

/* RAC5 role
 * Symbol: func_142270
 * Name: IgnoreIntegerArgument
 * Kind: descriptive
 * Subsystem: Rendering / Empty state hooks
 * Confidence: medium
 * Behavior: Does nothing. The one number it receives is not read.
 * Evidence: The body is only the return. The model queue LEVEL_01:0x07ED68
 *   and the water surface of LEVEL_16:0x17DD68 call such functions with a
 *   color between calls that set render states. The state that each one stood
 *   for is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x135FB8, LEVEL_02.REL + 0x13C348,
 *   LEVEL_03.REL + 0x134318 and 14 more placements of this source; 4548
 *   complete USA placements share this behavior
 */

/* Empty handler whose local callers pass an object and a byte-valued state. */
void func_142270(char *object, unsigned char state)
{
}

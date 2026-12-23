/* RAC5 role
 * Symbol: func_135E60
 * Name: IgnoreShotSettings
 * Kind: descriptive
 * Subsystem: Objects / Empty hooks
 * Confidence: high
 * Behavior: Does nothing. The four arguments, two pointers, a number and a
 *   float, are not read.
 * Evidence: The body is only the return. LEVEL_01:0x1A8288, the damage
 *   function of the shield charger, calls one with the reflected shot, its new
 *   owner, a kind and 10.0, and LEVEL_05:0x1638C8, the damage callback of a
 *   plant, calls one with the thrower, a point, a direction and an angle.
 *   These modules leave the function out.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x135E60, LEVEL_02.REL + 0x13C208,
 *   LEVEL_02.REL + 0x13C370 and 18 more placements of this source; 4541
 *   complete USA placements share this behavior
 */

/* LEVEL_01.REL:0x135E60 */
void func_135E60(void *first, void *second, int third, float fourth)
{
}

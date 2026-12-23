/* RAC5 role
 * Symbol: func_13C2C8
 * Name: IgnoreThrowAtTarget
 * Kind: descriptive
 * Subsystem: Objects / Empty hooks
 * Confidence: high
 * Behavior: Does nothing. The thrower, the point, the direction, the angle
 *   and the target are not read.
 * Evidence: The body is only the return. LEVEL_02:0x184950, the damage
 *   callback of the exploding sprout, calls it for mode 5 of the attacker with
 *   the same arguments as the function that throws in the other modes. The
 *   module leaves this throw out.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x13C2C8, LEVEL_07.REL + 0x138EB8; 4541
 *   complete USA placements share this behavior
 */

/* LEVEL_02.REL:0x13C2C8 */
void func_13C2C8(void *first, void *second, void *third, float fourth, void *fifth)
{
}

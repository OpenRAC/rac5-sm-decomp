/* RAC5 role
 * Symbol: func_1947D8
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_001F28EC is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_001F28EC is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1947D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1947D8 */
extern unsigned int D_001F28EC;

int func_1947D8(void *object)
{
    return D_001F28EC < 2u;
}

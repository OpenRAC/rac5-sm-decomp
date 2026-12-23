/* RAC5 role
 * Symbol: func_1B1150
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_0021D6AC is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_0021D6AC is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B1150; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1B1150 */
extern unsigned int D_0021D6AC;

int func_1B1150(void *object)
{
    return D_0021D6AC < 2u;
}

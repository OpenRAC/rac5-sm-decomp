/* RAC5 role
 * Symbol: func_19EFA8
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_00208A94 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_00208A94 is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x19EFA8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x19EFA8 */
extern unsigned int D_00208A94;

int func_19EFA8(void *object)
{
    return D_00208A94 < 2u;
}

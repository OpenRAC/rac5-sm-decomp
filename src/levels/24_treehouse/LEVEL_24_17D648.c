/* RAC5 role
 * Symbol: func_17D648
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_001D9964 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_001D9964 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x17D648; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x17D648 */
extern unsigned int D_001D9964;

int func_17D648(void *object)
{
    return D_001D9964 < 2u;
}

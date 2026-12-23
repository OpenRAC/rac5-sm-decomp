/* RAC5 role
 * Symbol: func_19D2A8
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_001F7C84 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_001F7C84 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x19D2A8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x19D2A8 */
extern unsigned int D_001F7C84;

int func_19D2A8(void *object)
{
    return D_001F7C84 < 2u;
}

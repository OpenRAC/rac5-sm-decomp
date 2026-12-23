/* RAC5 role
 * Symbol: func_180398
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_001DBECC is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_001DBECC is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x180398; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x180398 */
extern unsigned int D_001DBECC;

int func_180398(void *object)
{
    return D_001DBECC < 2u;
}

/* RAC5 role
 * Symbol: func_1ABDD0
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_002119FC is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_002119FC is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1ABDD0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1ABDD0 */
extern unsigned int D_002119FC;

int func_1ABDD0(void *object)
{
    return D_002119FC < 2u;
}

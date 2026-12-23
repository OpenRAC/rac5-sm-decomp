/* RAC5 role
 * Symbol: func_1AAB58
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_002221A4 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_002221A4 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1AAB58; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1AAB58 */
extern unsigned int D_002221A4;

int func_1AAB58(void *object)
{
    return D_002221A4 < 2u;
}

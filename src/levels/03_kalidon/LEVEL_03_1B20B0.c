/* RAC5 role
 * Symbol: func_1B20B0
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_00221A4C is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_00221A4C is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B20B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B20B0 */
extern unsigned int D_00221A4C;

int func_1B20B0(void *object)
{
    return D_00221A4C < 2u;
}

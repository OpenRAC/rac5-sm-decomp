/* RAC5 role
 * Symbol: func_1D1660
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_00252214 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_00252214 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1D1660; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1D1660 */
extern unsigned int D_00252214;

int func_1D1660(void *object)
{
    return D_00252214 < 2u;
}

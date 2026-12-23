/* RAC5 role
 * Symbol: func_1B9970
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_0021DAEC is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_0021DAEC is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B9970; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1B9970 */
extern unsigned int D_0021DAEC;

int func_1B9970(void *object)
{
    return D_0021DAEC < 2u;
}

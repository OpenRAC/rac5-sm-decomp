/* RAC5 role
 * Symbol: func_194B80
 * Name: CanReflectShot
 * Kind: inferred
 * Subsystem: Weapons / Shield charger
 * Confidence: low
 * Behavior: Tells whether a counter or level in D_001F7B44 is below 2. The
 *   object argument is not read.
 * Evidence: LEVEL_01:0x1A8288, the damage function of the shield charger,
 *   calls it with the weapon object before it sends a shot back. The meaning
 *   of D_001F7B44 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x194B80; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x194B80 */
extern unsigned int D_001F7B44;

int func_194B80(void *object)
{
    return D_001F7B44 < 2u;
}

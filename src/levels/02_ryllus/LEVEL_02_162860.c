/* RAC5 role
 * Symbol: func_162860
 * Name: FindObjectTouchedByBoulder
 * Kind: descriptive
 * Subsystem: Moby classes / Boulder
 * Confidence: medium
 * Behavior: Returns the first object of the wanted classes within 1.5 units
 *   of the position of the given object, or null.
 * Evidence: func_01CB90 searches two spatial sets for an object that a
 *   sphere touches and returns it. The update function of the boulder hits the
 *   returned object. The meaning of the filter values is not documented.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x162860; one complete USA placement
 */

/* LEVEL_02.REL:0x162860 */
extern void *func_01CB90(float, void *, int, int, int, int);

void *func_162860(char *record)
{
    return func_01CB90(1.5f, record + 0x30, 0x129, 0x101, 4, 1);
}

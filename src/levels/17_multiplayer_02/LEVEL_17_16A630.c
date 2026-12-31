/* RAC5 role
 * Symbol: func_16A630
 * Name: ForwardBuildingUpdate
 * Kind: descriptive
 * Subsystem: Multiplayer / Buildings
 * Confidence: high
 * Behavior: Passes the building object to its update routine.
 * Evidence: func_16A828 receives the incoming registers unchanged. The callee reads
 *   the state through the object at offset 0x58 and checks the generators.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16A630, one USA placement
 */

extern void func_16A828(unsigned char *object);

void func_16A630(unsigned char *object)
{
    func_16A828(object);
}

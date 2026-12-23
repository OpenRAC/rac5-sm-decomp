/* RAC5 role
 * Symbol: func_155F28
 * Name: LevelMP03Cog::update
 * Kind: recovered
 * Subsystem: Multiplayer 3 / Cog
 * Confidence: high
 * Behavior: Per-frame update of a cog that players carry. It runs the step
 *   of the cog with the frame time and then gives the cog a place in the table
 *   of its team when it does not have one yet.
 * Evidence: The class table of the module names this function as the update
 *   callback of LevelMP03Cog. func_1561C0 runs the state step and refreshes
 *   the collision entry, and func_156B98 searches three places for a free one.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x155F28; one complete USA placement
 */

/* LEVEL_18.REL:0x155F28 */
extern void func_1561C0(float step, void *value);
extern void func_156B98(void *value);

void func_155F28(float step, void *value) {
    func_1561C0(step, value);
    func_156B98(value);
}

/* RAC5 role
 * Symbol: func_1569D8
 * Name: ForwardEntryUpdate
 * Kind: descriptive
 * Subsystem: Multiplayer / Object updates
 * Confidence: high
 * Behavior: Passes the object and the scalar used to update each entry in its
 *   table.
 * Evidence: func_156B68 receives the incoming registers unchanged. The callee walks
 *   records at stride 0x18 and forwards the incoming float for each record.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1569D8, one USA placement
 */

extern void func_156B68(char *object, float value);

void func_1569D8(char *object, float value)
{
    func_156B68(object, value);
}

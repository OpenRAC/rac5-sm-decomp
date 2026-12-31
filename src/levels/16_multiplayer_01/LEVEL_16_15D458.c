/* RAC5 role
 * Symbol: func_15D458
 * Name: ForwardEntryUpdate
 * Kind: descriptive
 * Subsystem: Multiplayer / Object updates
 * Confidence: high
 * Behavior: Passes the object and the scalar used to update each entry in its
 *   table.
 * Evidence: func_15D5E8 receives the incoming registers unchanged. The callee walks
 *   records at stride 0x18 and forwards the incoming float for each record.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15D458, one USA placement
 */

extern void func_15D5E8(char *object, float value);

void func_15D458(char *object, float value)
{
    func_15D5E8(object, value);
}

/* RAC5 role
 * Symbol: func_15EF58
 * Name: ForwardEntryUpdate
 * Kind: descriptive
 * Subsystem: Multiplayer / Object updates
 * Confidence: high
 * Behavior: Passes the object and the scalar used to update each entry in its
 *   table.
 * Evidence: func_15F0E8 receives the incoming registers unchanged. The callee walks
 *   records at stride 0x18 and forwards the incoming float for each record.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15EF58, one USA placement
 */

extern void func_15F0E8(char *object, float value);

void func_15EF58(char *object, float value)
{
    func_15F0E8(object, value);
}

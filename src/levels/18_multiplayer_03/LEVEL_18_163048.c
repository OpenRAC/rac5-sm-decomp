/* RAC5 role
 * Symbol: func_163048
 * Name: ForwardEntryUpdate
 * Kind: descriptive
 * Subsystem: Multiplayer / Object updates
 * Confidence: high
 * Behavior: Passes the object and the scalar used to update each entry in its
 *   table.
 * Evidence: func_1631D8 receives the incoming registers unchanged. The callee walks
 *   records at stride 0x18 and forwards the incoming float for each record.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x163048, one USA placement
 */

extern void func_1631D8(char *object, float value);

void func_163048(char *object, float value)
{
    func_1631D8(object, value);
}

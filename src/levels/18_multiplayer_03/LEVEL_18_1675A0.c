/* RAC5 role
 * Symbol: func_1675A0
 * Name: RemoveRecordByKey
 * Kind: descriptive
 * Subsystem: Multiplayer / Records
 * Confidence: high
 * Behavior: Forwards a key to the removal routine, which fills a matching slot with
 *   the last record.
 * Evidence: func_1175A8 receives the incoming registers unchanged. The callee
 *   compares the incoming key against the table and decreases its count on a match.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1675A0, one USA placement
 */

extern void func_1175A8(unsigned int key);

void func_1675A0(unsigned int key)
{
    func_1175A8(key);
}

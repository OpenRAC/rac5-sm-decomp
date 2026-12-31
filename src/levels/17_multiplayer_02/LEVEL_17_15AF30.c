/* RAC5 role
 * Symbol: func_15AF30
 * Name: RemoveRecordByKey
 * Kind: descriptive
 * Subsystem: Multiplayer / Records
 * Confidence: high
 * Behavior: Forwards a key to the removal routine, which fills a matching slot with
 *   the last record.
 * Evidence: func_117F30 receives the incoming registers unchanged. The callee
 *   compares the incoming key against the table and decreases its count on a match.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15AF30, one USA placement
 */

extern void func_117F30(unsigned int key);

void func_15AF30(unsigned int key)
{
    func_117F30(key);
}

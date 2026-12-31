/* RAC5 role
 * Symbol: func_186DE0
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_09FB40 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x186DE0, one USA placement
 */

extern void func_09FB40(char *record);

void func_186DE0(char *record)
{
    func_09FB40(record);
}

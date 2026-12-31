/* RAC5 role
 * Symbol: func_1A9658
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_0AA440 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1A9658, one USA placement
 */

extern void func_0AA440(char *record);

void func_1A9658(char *record)
{
    func_0AA440(record);
}

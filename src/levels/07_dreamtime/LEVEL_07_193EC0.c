/* RAC5 role
 * Symbol: func_193EC0
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_0A1B20 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x193EC0, one USA placement
 */

extern void func_0A1B20(char *record);

void func_193EC0(char *record)
{
    func_0A1B20(record);
}

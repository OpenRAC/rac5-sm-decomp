/* RAC5 role
 * Symbol: func_171CC8
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_096888 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x171CC8, one USA placement
 */

extern void func_096888(char *record);

void func_171CC8(char *record)
{
    func_096888(record);
}

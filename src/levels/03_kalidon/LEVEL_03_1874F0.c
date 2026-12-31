/* RAC5 role
 * Symbol: func_1874F0
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_09F8C8 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1874F0, one USA placement
 */

extern void func_09F8C8(char *record);

void func_1874F0(char *record)
{
    func_09F8C8(record);
}

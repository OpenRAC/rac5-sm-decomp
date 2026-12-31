/* RAC5 role
 * Symbol: func_178758
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_09E0F8 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x178758, one USA placement
 */

extern void func_09E0F8(char *record);

void func_178758(char *record)
{
    func_09E0F8(record);
}

/* RAC5 role
 * Symbol: func_189420
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_0A0C20 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x189420, one USA placement
 */

extern void func_0A0C20(char *record);

void func_189420(char *record)
{
    func_0A0C20(record);
}

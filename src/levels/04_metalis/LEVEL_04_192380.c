/* RAC5 role
 * Symbol: func_192380
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_0A4D58 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x192380, one USA placement
 */

extern void func_0A4D58(char *record);

void func_192380(char *record)
{
    func_0A4D58(record);
}

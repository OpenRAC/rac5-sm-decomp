/* RAC5 role
 * Symbol: func_17A008
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_09A318 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17A008, one USA placement
 */

extern void func_09A318(char *record);

void func_17A008(char *record)
{
    func_09A318(record);
}

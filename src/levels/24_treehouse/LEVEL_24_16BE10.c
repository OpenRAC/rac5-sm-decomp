/* RAC5 role
 * Symbol: func_16BE10
 * Name: ResetLinkedRecord
 * Kind: descriptive
 * Subsystem: Objects / Linked lists
 * Confidence: high
 * Behavior: Forwards the record to the reset helper that restores its list links.
 * Evidence: func_0993C0 receives the incoming registers unchanged. The helper reads
 *   the incoming record and restores the sentinel at offset 0x0C.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x16BE10, one USA placement
 */

extern void func_0993C0(char *record);

void func_16BE10(char *record)
{
    func_0993C0(record);
}

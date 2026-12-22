/* RAC5 role
 * Symbol: func_01E644A8
 * Name: EmptyMemcardHook
 * Kind: descriptive
 * Subsystem: Memory card / Update
 * Confidence: high
 * Behavior: Does nothing and returns.
 * Evidence: MEMCARD_Update__Fv calls this body once. Its original purpose is
 *   unknown.
 * Scope: SCUS_976.15, BOOT 0x01E644A8, one placement
 */

/* USA boot 0x01E644A8, 8 bytes. Empty leaf. */
void func_01E644A8(void)
{
}

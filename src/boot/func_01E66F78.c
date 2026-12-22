/* RAC5 role
 * Symbol: func_01E66F78
 * Name: EmptyRenderHook
 * Kind: descriptive
 * Subsystem: Memory card screen / Rendering
 * Confidence: high
 * Behavior: Does nothing and returns.
 * Evidence: func_01E66148 calls this body just before func_01E66D50, which
 *   renders the frame. Its original purpose is unknown.
 * Scope: SCUS_976.15, BOOT 0x01E66F78, one placement
 */

/* USA boot 0x01E66F78, 8 bytes. Empty leaf. */
void func_01E66F78(void)
{
}

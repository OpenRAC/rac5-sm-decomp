/* RAC5 role
 * Symbol: RADCB_suspend_callback
 * Name: RADCB_suspend_callback
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Does nothing in this program: the body only returns.
 * Evidence: The boot symbol table names this address. BinkDoFrame and
 *   BinkSetSoundOnOff pass a handler number and its state, as they do for
 *   RADCB_resume_callback.
 * Scope: SCUS_976.15, BOOT 0x01EAB5F0, one placement
 */

/* USA boot 0x01EAB5F0, 8 bytes. */
void RADCB_suspend_callback(int handler, void *state) {
}

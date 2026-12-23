/* RAC5 role
 * Symbol: RADCB_suspend_2_callbacks
 * Name: RADCB_suspend_2_callbacks
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Does nothing in this program: the body only returns.
 * Evidence: The boot symbol table names this address. BinkNextFrame passes
 *   two handler numbers, each with its state.
 * Scope: SCUS_976.15, BOOT 0x01EAB5F8, one placement
 */

/* USA boot 0x01EAB5F8, 8 bytes. */
void RADCB_suspend_2_callbacks(int handler_1, void *state_1, int handler_2, void *state_2) {
}

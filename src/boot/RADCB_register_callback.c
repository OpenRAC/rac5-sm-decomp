/* RAC5 role
 * Symbol: RADCB_register_callback
 * Name: RADCB_register_callback
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Does nothing in this program: the body only returns.
 * Evidence: The boot symbol table names this address. BinkOpen passes four
 *   arguments: a handler number, a state and two functions that take the
 *   state.
 * Scope: SCUS_976.15, BOOT 0x01EAB5D0, one placement
 */

/* USA boot 0x01EAB5D0, 8 bytes. */
void RADCB_register_callback(int handler, void *state, int (*check)(void *state, int token),
                             void (*run)(void *state, int token)) {
}

/* RAC5 role
 * Symbol: RADCB_unregister_2_callbacks
 * Name: RADCB_unregister_2_callbacks
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Returns 0 and changes nothing in this program.
 * Evidence: The boot symbol table names this address. BinkClose passes two
 *   handler numbers, each with its state, and the constant 1. What the
 *   constant selects is not visible here.
 * Scope: SCUS_976.15, BOOT 0x01EAB5D8, one placement
 */

/* USA boot 0x01EAB5D8, 8 bytes. */
int RADCB_unregister_2_callbacks(int handler_1, void *state_1, int handler_2, void *state_2, int mode) {
    return 0;
}

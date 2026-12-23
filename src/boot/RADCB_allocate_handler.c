/* RAC5 role
 * Symbol: RADCB_allocate_handler
 * Name: RADCB_allocate_handler
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Does nothing in this program and returns the handler number 0.
 * Evidence: The boot symbol table names this address. BinkOpen passes a
 *   priority and gives the result to RADCB_register_callback and
 *   RADCB_resume_handler.
 * Scope: SCUS_976.15, BOOT 0x01EAB5C8, one placement
 */

/* USA boot 0x01EAB5C8, 8 bytes. */
int RADCB_allocate_handler(int priority) {
    return 0;
}

/* RAC5 role
 * Symbol: RADCB_resume_handler
 * Name: RADCB_resume_handler
 * Kind: recovered
 * Subsystem: RAD library / Callbacks
 * Confidence: high
 * Behavior: Does nothing in this program: the body only returns.
 * Evidence: The boot symbol table names this address. BinkOpen passes the
 *   handler number from RADCB_allocate_handler.
 * Scope: SCUS_976.15, BOOT 0x01EAB5E0, one placement
 */

/* USA boot 0x01EAB5E0, 8 bytes. */
void RADCB_resume_handler(int handler) {
}

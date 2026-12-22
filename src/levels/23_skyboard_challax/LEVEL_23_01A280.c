/* RAC5 role
 * Symbol: func_01A280
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 30 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x01A280; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x01A280 */
extern unsigned int D_001C27FC;

void func_01A280(void) {
    D_001C27FC = 9000;
}

/* RAC5 role
 * Symbol: func_01AB60
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 30 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x01AB60; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x01AB60 */
extern unsigned int D_001D91FC;

void func_01AB60(void) {
    D_001D91FC = 9000;
}

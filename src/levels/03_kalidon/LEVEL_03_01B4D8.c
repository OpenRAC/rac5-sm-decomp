/* RAC5 role
 * Symbol: func_01B4D8
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 30 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x01B4D8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x01B4D8 */
extern unsigned int D_00207A7C;

void func_01B4D8(void) {
    D_00207A7C = 9000;
}

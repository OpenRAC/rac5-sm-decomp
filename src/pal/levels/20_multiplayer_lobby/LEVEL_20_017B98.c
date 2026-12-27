/* RAC5 role
 * Symbol: func_017B98
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 25 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x017BC0
 */

/* FRONTEND.REL:0x002298 */
extern int D_00FD56C;

void func_017B98(void)
{
    D_00FD56C = 0x1D4C;
}

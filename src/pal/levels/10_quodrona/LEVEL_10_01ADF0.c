/* RAC5 role
 * Symbol: func_01ADF0
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 25 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x01AE48
 */

/* FRONTEND.REL:0x002298 */
extern int D_01F83FC;

void func_01ADF0(void)
{
    D_01F83FC = 0x1D4C;
}

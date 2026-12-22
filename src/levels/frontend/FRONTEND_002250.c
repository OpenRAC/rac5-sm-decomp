/* RAC5 role
 * Symbol: func_002250
 * Name: ResetIdleTimer
 * Kind: inferred
 * Subsystem: Input / Idle timer
 * Confidence: medium
 * Behavior: Sets a global counter to 9000.
 * Evidence: The controller update calls this function whenever a button or a
 *   stick is in use, and the menus call it when a page is opened, so the value
 *   is taken to be an idle time of five minutes at 30 frames per second. The
 *   function that counts it down is not identified.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x002250; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x002250 */
extern int D_0027E34;

void func_002250(void)
{
    D_0027E34 = 0x2328;
}

/* RAC5 role
 * Symbol: sceSifExitRpc
 * Name: sceSifExitRpc
 * Kind: recovered
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Shuts the command layer down and marks the remote-call layer as not
 *   initialized.
 * Evidence: The boot symbol table names this address and sceSifRebootIop calls
 *   it. sceSifInitRpc uses the same flag D_01EFEF54.
 * Scope: SCUS_976.15, BOOT 0x01ED3F28, one placement
 */

/* USA boot 0x01ED3F28, 36 bytes. sceSifExitCmd returns nothing. */
extern void sceSifExitCmd(void);
extern int D_01EFEF54;

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    D_01EFEF54 = 0;
}

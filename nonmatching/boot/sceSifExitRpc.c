/* USA boot 0x01ED3F28. Exit the command transport, then clear the RPC init flag.
 * The pinned 36-byte body differs in two words starting at +0x10.
 * Reopen with a measured compiler lowering for the store's address register.
 */
extern int sceSifExitCmd(void);
extern int D_01EFEF54;

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    D_01EFEF54 = 0;
}

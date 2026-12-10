/* USA boot 0x01ED3F28. Exit the command transport, then clear the RPC init flag.
 * Measured 10 December 2026: all 36 body bytes are exact after an isolated
 * SN link under pinned -O2 -G0 with the GNU assembler, with the transport
 * exit declared as returning nothing. Rebuilt tools; unaccepted witness.
 */
extern void sceSifExitCmd(void);
extern int D_01EFEF54;

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    D_01EFEF54 = 0;
}

/* RAC5 role
 * Symbol: snd_ResolveBankXREFS
 * Name: snd_ResolveBankXREFS
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 8 without parameters, which makes the driver
 *   resolve the references between its loaded sound banks. Asks for no
 *   callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number only. The two bank
 *   loaders of the SND layer call this function after a bank is loaded.
 * Scope: SCUS_976.15, BOOT 0x01E94D60, one placement
 */

/* USA boot 0x01E94D60, 44 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_ResolveBankXREFS(void) {
    snd_SendIOPCommandNoWait(8, 0, 0, 0, 0);
}

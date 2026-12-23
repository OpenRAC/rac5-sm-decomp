/* RAC5 role
 * Symbol: snd_UnloadBank
 * Name: snd_UnloadBank
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 6 with a bank handle, which removes a sound bank
 *   from the driver. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the handle.
 *   GLOBALWAD_ReleasePlayerWad__Fv and GLOBALWAD_ReleaseTransitionBank__Fv
 *   pass the banks that they loaded.
 * Scope: SCUS_976.15, BOOT 0x01E94D90, one placement
 */

/* USA boot 0x01E94D90, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_UnloadBank(int bank) {
    snd_SendIOPCommandNoWait(6, 4, &bank, 0, 0);
}

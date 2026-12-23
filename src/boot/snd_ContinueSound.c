/* RAC5 role
 * Symbol: snd_ContinueSound
 * Name: snd_ContinueSound
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x14 with one sound handle, which continues a
 *   paused sound. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the handle.
 *   SND_PausePositionalSound__FP14SND_Positionalb calls this function to end a
 *   pause.
 * Scope: SCUS_976.15, BOOT 0x01E94F98, one placement
 */

/* USA boot 0x01E94F98, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_ContinueSound(int sound) {
    snd_SendIOPCommandNoWait(0x14, 4, &sound, 0, 0);
}

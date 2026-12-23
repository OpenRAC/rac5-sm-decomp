/* RAC5 role
 * Symbol: snd_PauseSound
 * Name: snd_PauseSound
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x13 with one sound handle, which pauses the
 *   sound. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the handle.
 *   SND_PausePositionalSound__FP14SND_Positionalb calls this function to start
 *   a pause.
 * Scope: SCUS_976.15, BOOT 0x01E94F68, one placement
 */

/* USA boot 0x01E94F68, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_PauseSound(int sound) {
    snd_SendIOPCommandNoWait(0x13, 4, &sound, 0, 0);
}

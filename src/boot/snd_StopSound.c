/* RAC5 role
 * Symbol: snd_StopSound
 * Name: snd_StopSound
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x15 with one sound handle, which stops the
 *   sound. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the handle.
 *   SND_StopPositionalSound__FP14SND_Positionalb is one caller.
 * Scope: SCUS_976.15, BOOT 0x01E94ED0, one placement
 */

/* USA boot 0x01E94ED0, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_StopSound(int sound) {
    snd_SendIOPCommandNoWait(0x15, 4, &sound, 0, 0);
}

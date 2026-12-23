/* RAC5 role
 * Symbol: snd_StopAllSounds
 * Name: snd_StopAllSounds
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x18 without parameters, which stops every sound.
 *   Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number only.
 *   SND_StopSoundsImmediate__Fb calls this function and then waits until all
 *   sounds have ended.
 * Scope: SCUS_976.15, BOOT 0x01E94FC8, one placement
 */

/* USA boot 0x01E94FC8, 44 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_StopAllSounds(void) {
    snd_SendIOPCommandNoWait(0x18, 0, 0, 0, 0);
}

/* RAC5 role
 * Symbol: snd_PauseAllSoundsInGroup
 * Name: snd_PauseAllSoundsInGroup
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x16 with a mask of sound groups, which pauses
 *   their sounds. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the mask.
 *   SND_PauseSoundsImmediate__Fv passes a mask with every bit set.
 * Scope: SCUS_976.15, BOOT 0x01E94FF8, one placement
 */

/* USA boot 0x01E94FF8, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_PauseAllSoundsInGroup(int group) {
    snd_SendIOPCommandNoWait(0x16, 4, &group, 0, 0);
}

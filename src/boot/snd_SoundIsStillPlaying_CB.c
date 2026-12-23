/* RAC5 role
 * Symbol: snd_SoundIsStillPlaying_CB
 * Name: snd_SoundIsStillPlaying_CB
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x19 with one sound handle, which asks whether
 *   the sound still plays. The driver calls the given function with the answer
 *   and the given argument.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number, the handle and the
 *   callback with its argument. SND_StopSoundsImmediate__Fb and
 *   SND_UpdateATRAC__Fv pass callbacks that end a sound.
 * Scope: SCUS_976.15, BOOT 0x01E95028, one placement
 */

/* USA boot 0x01E95028, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SoundIsStillPlaying_CB(int sound, int callback, long argument) {
    snd_SendIOPCommandNoWait(0x19, 4, &sound,
                             (void (*)(int, long))callback, argument);
}

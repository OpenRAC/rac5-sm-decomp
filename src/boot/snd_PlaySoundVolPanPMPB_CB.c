/* RAC5 role
 * Symbol: snd_PlaySoundVolPanPMPB_CB
 * Name: snd_PlaySoundVolPanPMPB_CB
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x11 with a sound, its volume, pan and two pitch
 *   values and bend, which starts the sound. The driver calls the given
 *   function with its result and the given argument.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number, a 24-byte parameter
 *   block and the callback with its argument.
 *   SND_PlayPositionalSound__FP14SND_PositionalUi passes the positional sound
 *   as the argument.
 * Scope: SCUS_976.15, BOOT 0x01E94E70, one placement
 */

/* USA boot 0x01E94E70, 72 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_PlaySoundVolPanPMPB_CB(int sound, int volume, int pan, int pitch,
                                int pitchMod, int pitchBend, int callback,
                                int argument) {
    int params[6];

    params[0] = sound;
    params[1] = volume;
    params[2] = pan;
    params[3] = pitch;
    params[4] = pitchMod;
    params[5] = pitchBend;
    snd_SendIOPCommandNoWait(0x11, 0x18, params,
                             (void (*)(int, long))callback, argument);
}

/* RAC5 role
 * Symbol: snd_SetSoundVolPan
 * Name: snd_SetSoundVolPan
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x1B with a sound handle, a volume and a pan
 *   position, which changes a playing sound. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the three values.
 *   SND_UpdateATRAC__Fv passes a volume scaled by 1024 and the pan value -2.
 * Scope: SCUS_976.15, BOOT 0x01E95058, one placement
 */

/* USA boot 0x01E95058, 60 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SetSoundVolPan(int sound, int volume, int pan) {
    int params[3];

    params[0] = sound;
    params[1] = volume;
    params[2] = pan;
    snd_SendIOPCommandNoWait(0x1B, 0xC, params, 0, 0);
}

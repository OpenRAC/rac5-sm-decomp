/* RAC5 role
 * Symbol: snd_SetSoundParams_CB
 * Name: snd_SetSoundParams_CB
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x21 with a sound handle and five parameters,
 *   which changes a playing sound. The driver calls the given function with
 *   its result and the given argument.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number, a 24-byte parameter
 *   block and the callback with its argument. The name gives the purpose; the
 *   meaning of the five parameters is open.
 * Scope: SCUS_976.15, BOOT 0x01E950E8, one placement
 */

/* USA boot 0x01E950E8, 72 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SetSoundParams_CB(int sound, int a1, int a2, int a3, int a4, int a5,
                           int callback, int argument) {
    int params[6];

    params[0] = sound;
    params[1] = a1;
    params[2] = a2;
    params[3] = a3;
    params[4] = a4;
    params[5] = a5;
    snd_SendIOPCommandNoWait(0x21, 0x18, params,
                             (void (*)(int, long))callback, argument);
}

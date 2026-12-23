/* RAC5 role
 * Symbol: snd_SetMasterVolume
 * Name: snd_SetMasterVolume
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 9 with a volume group and its new level, which
 *   sets a master volume. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the two values.
 *   SND_Update__FPC7MATRIX4T0 passes groups 1 and 2 with levels scaled by
 *   1024.
 * Scope: SCUS_976.15, BOOT 0x01E94DC0, one placement
 */

/* USA boot 0x01E94DC0, 52 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SetMasterVolume(int group, int volume) {
    int args[2];
    args[0] = group;
    args[1] = volume;
    snd_SendIOPCommandNoWait(9, 8, args, 0, 0);
}

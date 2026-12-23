/* RAC5 role
 * Symbol: snd_SetPlaybackMode
 * Name: snd_SetPlaybackMode
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0xB with the output mode of the driver. Asks for
 *   no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the mode.
 *   SND_SetOutputMode__Fi passes 0, 1 or 2; SND_InitScream__Fv passes 0.
 * Scope: SCUS_976.15, BOOT 0x01E94E00, one placement
 */

/* USA boot 0x01E94E00, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SetPlaybackMode(int mode) {
    snd_SendIOPCommandNoWait(0xB, 4, &mode, 0, 0);
}

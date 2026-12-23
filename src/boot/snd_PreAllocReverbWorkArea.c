/* RAC5 role
 * Symbol: snd_PreAllocReverbWorkArea
 * Name: snd_PreAllocReverbWorkArea
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x51 with two values, which reserves the reverb
 *   work area of the driver. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the two values.
 *   SND_InitScream__Fv passes 3 and 0. The name gives the purpose; the meaning
 *   of the two values is open.
 * Scope: SCUS_976.15, BOOT 0x01E95B90, one placement
 */

/* USA boot 0x01E95B90, 52 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_PreAllocReverbWorkArea(int mode, int size) {
    int args[2];

    args[0] = mode;
    args[1] = size;
    snd_SendIOPCommandNoWait(0x51, 8, args, 0, 0);
}

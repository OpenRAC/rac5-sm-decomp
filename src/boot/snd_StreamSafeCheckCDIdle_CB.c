/* RAC5 role
 * Symbol: snd_StreamSafeCheckCDIdle_CB
 * Name: snd_StreamSafeCheckCDIdle_CB
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x36 with one word, which asks the driver whether
 *   the disc drive is idle. The driver calls the given function with the
 *   answer and the given argument.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number, the word and the
 *   callback with its argument. The name gives the purpose; the meaning of the
 *   word is open.
 * Scope: SCUS_976.15, BOOT 0x01E95A78, one placement
 */

/* USA boot 0x01E95A78, 48 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int size, void *buffer,
                                     void (*callback)(int, long),
                                     long argument);

void snd_StreamSafeCheckCDIdle_CB(int mode, int callback, long argument) {
    int request = mode;
    snd_SendIOPCommandNoWait(0x36, 4, &request,
                             (void (*)(int, long))callback, argument);
}

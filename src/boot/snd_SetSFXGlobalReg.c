/* RAC5 role
 * Symbol: snd_SetSFXGlobalReg
 * Name: snd_SetSFXGlobalReg
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Queues command 0x67 with a register number and a signed byte,
 *   which sets one global register of the sound scripts. Asks for no callback.
 * Evidence: The boot symbol table names this address.
 *   snd_SendIOPCommandNoWait receives the command number and the two values.
 *   SND_SetGlobalSoundRegister__FUiScUi is the caller.
 * Scope: SCUS_976.15, BOOT 0x01E94F28, one placement
 */

/* USA boot 0x01E94F28, 60 bytes. */
extern void snd_SendIOPCommandNoWait(int command, int length, void *data,
                                     void (*callback)(int, long),
                                     long argument);

void snd_SetSFXGlobalReg(int reg, signed char value) {
    int args[2];
    args[0] = reg;
    args[1] = value;
    snd_SendIOPCommandNoWait(0x67, 8, args, 0, 0);
}

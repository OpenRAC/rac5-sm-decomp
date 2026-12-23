/* RAC5 role
 * Symbol: sceSifLoadStartModule
 * Name: sceSifLoadStartModule
 * Kind: recovered
 * Subsystem: SIF / Module loading
 * Confidence: high
 * Behavior: Loads a module of the I/O processor from a path with arguments
 *   and stores the result of its start. Returns the module number or a
 *   negative error.
 * Evidence: The boot symbol table names this address. func_01ED8590 sends
 *   the request with command 0 and stores the start result through its fourth
 *   argument.
 * Scope: SCUS_976.15, BOOT 0x01ED87D8, one placement
 */

/* USA boot 0x01ED87D8, 28 bytes. */
extern int func_01ED8590(const char *path, int length, const char *arguments, int *reply, int command);

int sceSifLoadStartModule(char *path, int arglen, char *args, int *modres) {
    return func_01ED8590(path, arglen, args, modres, 0);
}

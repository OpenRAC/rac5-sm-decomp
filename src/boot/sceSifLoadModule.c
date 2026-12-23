/* RAC5 role
 * Symbol: sceSifLoadModule
 * Name: sceSifLoadModule
 * Kind: recovered
 * Subsystem: SIF / Module loading
 * Confidence: high
 * Behavior: Loads a module of the I/O processor from a path with arguments.
 *   The result of the module start is dropped. Returns the module number or a
 *   negative error.
 * Evidence: The boot symbol table names this address. func_01ED8590 sends
 *   the request with command 0; the start result goes to a local that is not
 *   read.
 * Scope: SCUS_976.15, BOOT 0x01ED87B8, one placement
 */

/* USA boot 0x01ED87B8, 32 bytes. */
extern int func_01ED8590(const char *path, int length, const char *arguments, int *reply, int command);

int sceSifLoadModule(char *path, int arglen, char *args) {
    int modres;

    return func_01ED8590(path, arglen, args, &modres, 0);
}

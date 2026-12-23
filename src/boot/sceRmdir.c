/* RAC5 role
 * Symbol: sceRmdir
 * Name: sceRmdir
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Removes a directory through the file service of the I/O
 *   processor. Returns the result of the service or -11.
 * Evidence: The boot symbol table names this address. func_01ED6478 sends
 *   the path with command 8 and waits for the answer.
 * Scope: SCUS_976.15, BOOT 0x01ED6800, one placement
 */

/* USA boot 0x01ED6800, 28 bytes. */
extern int func_01ED6478(const char *path, int command);

int sceRmdir(char *path) {
    return func_01ED6478(path, 8);
}

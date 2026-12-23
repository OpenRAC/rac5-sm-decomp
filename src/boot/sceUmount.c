/* RAC5 role
 * Symbol: sceUmount
 * Name: sceUmount
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Unmounts a file system through the file service of the I/O
 *   processor. Returns the result of the service or -11.
 * Evidence: The boot symbol table names this address. func_01ED6478 sends
 *   the path with command 21 and waits for the answer.
 * Scope: SCUS_976.15, BOOT 0x01ED7880, one placement
 */

/* USA boot 0x01ED7880, 28 bytes. */
extern int func_01ED6478(const char *path, int command);

int sceUmount(char *path) {
    return func_01ED6478(path, 0x15);
}

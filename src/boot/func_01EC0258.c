/* RAC5 role
 * Symbol: func_01EC0258
 * Name: OpenCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Opens a memory card file with the given flags, waits for the end
 *   and returns the descriptor or a negative error; -2 stands for a path that
 *   is too long.
 * Evidence: mcdrvRegisterDevices stores this address in the open slot of the
 *   memory card driver. The body calls func_01EBFDB8, sceMcOpen and sceMcSync.
 *   func_01EBFB60 turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0258, one placement
 */

/* USA boot 0x01EC0258, 120 bytes. */
extern int sceMcOpen(int port, int slot, char *name, int mode);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);
extern int func_01EBFDB8(const char *path, char *card_path);

int func_01EC0258(const char *path, int flags)
{
    char card_path[72];
    int command;
    int result;

    if (func_01EBFDB8(path, card_path) == 0)
        return -2;
    sceMcOpen(path[2] - '0', path[3] - '0', card_path, flags);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

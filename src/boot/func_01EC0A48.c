/* RAC5 role
 * Symbol: func_01EC0A48
 * Name: RemoveCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Removes a file or an empty directory from the memory card, waits
 *   for the end and returns 0 or a negative error; -2 stands for a path that
 *   is too long.
 * Evidence: mcdrvRegisterDevices stores this address in the file removal
 *   slot of the memory card driver. The directory removal slot holds the same
 *   address. The body calls func_01EBFDB8, sceMcDelete and sceMcSync.
 *   func_01EBFB60 turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0A48, one placement
 */

/* USA boot 0x01EC0A48, 104 bytes. */
extern int sceMcDelete(int port, int slot, char *name);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);
extern int func_01EBFDB8(const char *path, char *card_path);

int func_01EC0A48(const char *path)
{
    char card_path[72];
    int command;
    int result;

    if (func_01EBFDB8(path, card_path) == 0)
        return -2;
    sceMcDelete(path[2] - '0', path[3] - '0', card_path);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

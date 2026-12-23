/* RAC5 role
 * Symbol: func_01EC0B28
 * Name: MakeCardDirectory
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Creates a directory on the memory card, waits for the end and
 *   returns 0 or a negative error; -2 stands for a path that is too long. The
 *   mode is not used.
 * Evidence: mcdrvRegisterDevices stores this address in the directory
 *   creation slot of the memory card driver. The body calls func_01EBFDB8,
 *   sceMcMkdir and sceMcSync. func_01EBFB60 turns the library result into an
 *   error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0B28, one placement
 */

/* USA boot 0x01EC0B28, 104 bytes. */
extern int sceMcMkdir(int port, int slot, const char *name);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);
extern int func_01EBFDB8(const char *path, char *card_path);

int func_01EC0B28(const char *path, int mode)
{
    char card_path[72];
    int command;
    int result;

    if (func_01EBFDB8(path, card_path) == 0)
        return -2;
    sceMcMkdir(path[2] - '0', path[3] - '0', card_path);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

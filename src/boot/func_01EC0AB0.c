/* RAC5 role
 * Symbol: func_01EC0AB0
 * Name: RenameCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Renames a memory card file or directory, waits for the end and
 *   returns 0 or a negative error. The old path is made absolute first; the
 *   new name goes to the library as it is.
 * Evidence: mcdrvRegisterDevices stores this address in the rename slot of
 *   the memory card driver. The body calls func_01EBFDB8 for the old path
 *   only, then sceMcRename and sceMcSync. func_01EBFB60 turns the library
 *   result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0AB0, one placement
 */

/* USA boot 0x01EC0AB0, 120 bytes. Rename operation of the memory card
 * device. The new name goes to the library as it is.
 */
extern int sceMcRename(int port, int slot, char *name1, char *name2);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);
extern int func_01EBFDB8(const char *path, char *card_path);

int func_01EC0AB0(const char *old_path, const char *new_path)
{
    char card_path[72];
    int command;
    int result;

    if (func_01EBFDB8(old_path, card_path) == 0)
        return -2;
    sceMcRename(old_path[2] - '0', old_path[3] - '0', card_path, (char *)new_path);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

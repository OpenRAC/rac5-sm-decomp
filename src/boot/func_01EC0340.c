/* RAC5 role
 * Symbol: func_01EC0340
 * Name: CloseCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Closes an open memory card file, waits for the end of the
 *   command and returns 0 or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the close slot of
 *   the memory card driver. The body calls sceMcClose and sceMcSync.
 *   func_01EBFB60 turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0340, one placement
 */

/* USA boot 0x01EC0340, 52 bytes. */
extern int sceMcClose(int file_descriptor);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);

int func_01EC0340(int fd)
{
    int command;
    int result;

    sceMcClose(fd);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

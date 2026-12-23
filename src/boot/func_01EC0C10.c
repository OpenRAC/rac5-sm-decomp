/* RAC5 role
 * Symbol: func_01EC0C10
 * Name: FlushCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Writes the pending data of an open memory card file, waits for
 *   the end of the command and returns 0 or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the flush slot of
 *   the memory card driver. The body calls sceMcFlush and sceMcSync.
 *   func_01EBFB60 turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0C10, one placement
 */

/* USA boot 0x01EC0C10, 52 bytes. */
extern int sceMcFlush(int file_descriptor);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);

int func_01EC0C10(int fd)
{
    int command;
    int result;

    sceMcFlush(fd);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

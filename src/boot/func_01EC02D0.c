/* RAC5 role
 * Symbol: func_01EC02D0
 * Name: ReadCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Reads from an open memory card file, waits for the end of the
 *   command and returns the byte count or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the read slot of the
 *   memory card driver. The body calls sceMcRead and sceMcSync. func_01EBFB60
 *   turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC02D0, one placement
 */

/* USA boot 0x01EC02D0, 52 bytes. */
extern int sceMcRead(int fd, void *buf, int count);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);

int func_01EC02D0(int fd, void *dst, int size)
{
    int command;
    int result;

    sceMcRead(fd, dst, size);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

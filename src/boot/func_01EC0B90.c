/* RAC5 role
 * Symbol: func_01EC0B90
 * Name: FormatCard
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Formats the memory card whose port and slot digits stand in the
 *   device name, waits for the end and returns 0 or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the device format
 *   slot of the memory card driver. The body calls sceMcFormat with the
 *   characters 2 and 3 of the name. func_01EBFB60 turns the library result
 *   into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0B90, one placement
 */

/* USA boot 0x01EC0B90, 64 bytes. */
extern int sceMcFormat(int port, int slot);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);

int func_01EC0B90(const char *device)
{
    int command;
    int result;

    sceMcFormat(device[2] - '0', device[3] - '0');
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}

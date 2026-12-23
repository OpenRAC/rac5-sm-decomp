/* RAC5 role
 * Symbol: func_01EBE7C8
 * Name: GetPartitionFreeSpace
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: medium
 * Behavior: Asks a mounted partition for two values: stores the answer of
 *   command 0x5001 as the total and that of command 0x5002 as the free amount.
 *   Returns the second answer.
 * Evidence: hdddrvRegisterDevice stores this address in the free space slot
 *   of the hard disk driver. Both values come from sceDevctl. Which command
 *   stands for the total follows from the parameter names of the driver table,
 *   not from this code.
 * Scope: SCUS_976.15, BOOT 0x01EBE7C8, one placement
 */

/* USA boot 0x01EBE7C8, 116 bytes. */
extern int sceDevctl(const char *device, int command, const void *argument,
                     unsigned argument_size, void *output, unsigned output_size);

int func_01EBE7C8(const char *device, int *free_space, int *total_space)
{
    *total_space = sceDevctl(device, 0x5001, 0, 0, 0, 0);
    return *free_space = sceDevctl(device, 0x5002, 0, 0, 0, 0);
}

/* RAC5 role
 * Symbol: func_01EBE420
 * Name: FormatHardDisk
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Formats the hard disk device without a block device and without
 *   options and returns the result.
 * Evidence: hdddrvRegisterDevice stores this address in the device format
 *   slot of the hard disk driver. The body only calls sceFormat.
 * Scope: SCUS_976.15, BOOT 0x01EBE420, one placement
 */

/* USA boot 0x01EBE420, 36 bytes. */
extern int sceFormat(const char *device, const char *block_device,
                     const void *arguments, int argument_size);

int func_01EBE420(const char *device)
{
    return sceFormat(device, 0, 0, 0);
}

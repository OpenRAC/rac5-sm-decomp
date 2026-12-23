/* RAC5 role
 * Symbol: func_01EBE940
 * Name: UnmountHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Unmounts the file system of the given mount point and returns
 *   the result.
 * Evidence: hdddrvRegisterDevice stores this address in the unmount slot of
 *   the hard disk driver. The body only calls sceUmount.
 * Scope: SCUS_976.15, BOOT 0x01EBE940, one placement
 */

/* USA boot 0x01EBE940, 28 bytes. */
extern int sceUmount(char *path);

int func_01EBE940(const char *device)
{
    return sceUmount((char *)device);
}

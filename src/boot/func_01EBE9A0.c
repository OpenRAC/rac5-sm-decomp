/* RAC5 role
 * Symbol: func_01EBE9A0
 * Name: SynchronizeHardDisk
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Writes the pending data of the hard disk device and returns the
 *   result.
 * Evidence: hdddrvRegisterDevice stores this address in the synchronize slot
 *   of the hard disk driver. The body calls sceSync with a flag of 0.
 * Scope: SCUS_976.15, BOOT 0x01EBE9A0, one placement
 */

/* USA boot 0x01EBE9A0, 28 bytes. */
extern int sceSync(char *path, int flag);

int func_01EBE9A0(const char *device)
{
    return sceSync((char *)device, 0);
}

/* RAC5 role
 * Symbol: func_01EBE3C0
 * Name: OpenHardDiskFile
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Opens a file on the hard disk device with the given flags and
 *   mode and returns the descriptor or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the open slot of the
 *   hard disk driver. The body only calls sceOpen.
 * Scope: SCUS_976.15, BOOT 0x01EBE3C0, one placement
 */

/* USA boot 0x01EBE3C0, 28 bytes. */
extern int sceOpen(const unsigned char *path, int flags, ...);

int func_01EBE3C0(const char *path, int flags, int mode)
{
    return sceOpen((const unsigned char *)path, flags, mode);
}

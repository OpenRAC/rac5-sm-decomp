/* RAC5 role
 * Symbol: func_01EC0F78
 * Name: OpenHostFile
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Opens a file on the host device with the given flags and mode
 *   and returns the descriptor or a negative error.
 * Evidence: hostdrvRegisterDevice stores this address in the open slot of
 *   the host driver. The body only calls sceOpen.
 * Scope: SCUS_976.15, BOOT 0x01EC0F78, one placement
 */

/* USA boot 0x01EC0F78, 28 bytes. */
extern int sceOpen(const unsigned char *path, int flags, ...);

int func_01EC0F78(const char *path, int flags, int mode)
{
    return sceOpen((const unsigned char *)path, flags, mode);
}

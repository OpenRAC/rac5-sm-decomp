/* RAC5 role
 * Symbol: func_01EC0FD8
 * Name: RebootIopFromHost
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Reboots the I/O processor with an image from the host device and
 *   returns the result.
 * Evidence: hostdrvRegisterDevice stores this address in the reboot slot of
 *   the host driver. The body only calls sceSifRebootIop.
 * Scope: SCUS_976.15, BOOT 0x01EC0FD8, one placement
 */

/* USA boot 0x01EC0FD8, 28 bytes. */
extern int sceSifRebootIop(const char *img);

int func_01EC0FD8(const char *image)
{
    return sceSifRebootIop(image);
}

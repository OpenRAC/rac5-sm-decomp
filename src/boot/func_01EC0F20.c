/* RAC5 role
 * Symbol: func_01EC0F20
 * Name: GetHostFileStatus
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Reads the status record of a path on the host device and returns
 *   the result.
 * Evidence: hostdrvRegisterDevice stores this address in the status query
 *   slot of the host driver. The body only calls sceGetstat.
 * Scope: SCUS_976.15, BOOT 0x01EC0F20, one placement
 */

/* USA boot 0x01EC0F20, 28 bytes. */
extern int sceGetstat(unsigned char *path, void *stat);

int func_01EC0F20(unsigned char *path, void *stat)
{
    return sceGetstat(path, stat);
}

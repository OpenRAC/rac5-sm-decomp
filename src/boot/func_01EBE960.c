/* RAC5 role
 * Symbol: func_01EBE960
 * Name: GetHardDiskFileStatus
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Reads the status record of a path on the hard disk device and
 *   returns the result.
 * Evidence: hdddrvRegisterDevice stores this address in the status query
 *   slot of the hard disk driver. The body only calls sceGetstat.
 * Scope: SCUS_976.15, BOOT 0x01EBE960, one placement
 */

/* USA boot 0x01EBE960, 28 bytes. */
extern int sceGetstat(unsigned char *path, void *stat);

int func_01EBE960(const char *path, void *stat)
{
    return sceGetstat((unsigned char *)path, stat);
}

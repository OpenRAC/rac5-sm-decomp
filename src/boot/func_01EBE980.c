/* RAC5 role
 * Symbol: func_01EBE980
 * Name: ChangeHardDiskFileStatus
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Writes the selected fields of a status record for a path on the
 *   hard disk device and returns the result.
 * Evidence: hdddrvRegisterDevice stores this address in the status change
 *   slot of the hard disk driver. The body only calls sceChstat with the same
 *   three arguments.
 * Scope: SCUS_976.15, BOOT 0x01EBE980, one placement
 */

/* USA boot 0x01EBE980, 28 bytes. */
struct FileStat;

extern int sceChstat(const unsigned char *path, const struct FileStat *stat, unsigned int mask);

int func_01EBE980(const char *path, void *stat, int mask)
{
    return sceChstat((const unsigned char *)path, stat, mask);
}

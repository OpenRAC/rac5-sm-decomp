/* RAC5 role
 * Symbol: func_01EBE6C0
 * Name: EnlargeHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Enlarges a partition by a size with a given mode. Returns 0 or a
 *   negative error, -1049 for a bad size.
 * Evidence: hdddrvRegisterDevice stores this address in the partition
 *   extension slot of the hard disk driver. The body joins device and
 *   partition name with a comma and calls hddsvcAddSpaceToPartition. The size
 *   must lie between 128 and 8320 and be a multiple of 128; it is multiplied
 *   by 2048 for the service call.
 * Scope: SCUS_976.15, BOOT 0x01EBE6C0, one placement
 */

/* USA boot 0x01EBE6C0, 160 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int hddsvcAddSpaceToPartition(const unsigned char *path, unsigned int size, int mode);
extern const char D_01F26160[];   /* "," */

int func_01EBE6C0(const char *device, const char *partition, int size, int option)
{
    char path[256];
    unsigned int sectors;

    if (size < 128 || size > 8320 || size % 128 != 0)
        return -0x419;
    sectors = size << 11;
    strcpy(path, device);
    if (partition != 0 && strlen(partition) != 0) {
        strcat(path, D_01F26160);
        strcat(path, partition);
    }
    return hddsvcAddSpaceToPartition((const unsigned char *)path, sectors, option);
}

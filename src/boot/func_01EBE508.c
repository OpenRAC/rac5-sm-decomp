/* RAC5 role
 * Symbol: func_01EBE508
 * Name: CreateHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Creates a partition of a given size and mode with a name and an
 *   option text. Returns 0 or a negative error, -1049 for a bad size.
 * Evidence: hdddrvRegisterDevice stores this address in the partition
 *   creation slot of the hard disk driver. The body joins device, name and
 *   options with commas and calls hddsvcCreatePartition. The size must lie
 *   between 128 and 8320 and be a multiple of 128; it is multiplied by 2048
 *   for the service call.
 * Scope: SCUS_976.15, BOOT 0x01EBE508, one placement
 */

/* USA boot 0x01EBE508, 208 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int hddsvcCreatePartition(char *path, unsigned int size, int mode);
extern const char D_01F26160[];   /* "," */

int func_01EBE508(const char *device, const char *partition, const char *options,
                  int size, int flags)
{
    char path[256];
    unsigned int sectors;

    if (size < 128 || size > 8320 || size % 128 != 0)
        return -0x419;
    sectors = size << 11;
    strcpy(path, device);
    strcat(path, D_01F26160);
    if (partition != 0)
        strcat(path, partition);
    strcat(path, D_01F26160);
    if (options != 0)
        strcat(path, options);
    strcat(path, D_01F26160);
    return hddsvcCreatePartition(path, sectors, flags);
}

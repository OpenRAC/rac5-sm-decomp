/* RAC5 role
 * Symbol: func_01EBE448
 * Name: FormatHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Formats a partition with the partition file system. Passes one
 *   option word, or that word with the pair 0x2D66 and a second value when the
 *   second value is not 0. Returns the result.
 * Evidence: hdddrvRegisterDevice stores this address in the partition format
 *   slot of the hard disk driver. The body joins device and partition name
 *   with a comma and calls sceFormat for the device pfs:. The meaning of the
 *   three words is not shown here.
 * Scope: SCUS_976.15, BOOT 0x01EBE448, one placement
 */

/* USA boot 0x01EBE448, 188 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceFormat(const char *device, const char *block_device,
                     const void *arguments, int argument_size);
extern const char D_01F260A0[];   /* "pfs:" */
extern const char D_01F26160[];   /* "," */

int func_01EBE448(const char *device, const char *partition, int option, int flags)
{
    int arguments[3];
    char path[256];
    int count = 1;

    strcpy(path, device);
    if (partition != 0 && strlen(partition) != 0) {
        strcat(path, D_01F26160);
        strcat(path, partition);
    }
    arguments[0] = option;
    if (flags != 0) {
        arguments[1] = 0x2D66;
        arguments[2] = flags;
        count = 3;
    }
    return sceFormat(D_01F260A0, path, arguments, count * sizeof(int));
}

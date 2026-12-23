/* RAC5 role
 * Symbol: func_01EBE5D8
 * Name: OpenHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Joins the device, the partition name and a second name with
 *   commas and opens the result with the given flags. Returns the descriptor
 *   or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the partition open
 *   slot of the hard disk driver. Empty and missing names are left out. The
 *   body calls strcat with the comma D_01F26160 between the parts and sceOpen;
 *   what the second name stands for is not shown here.
 * Scope: SCUS_976.15, BOOT 0x01EBE5D8, one placement
 */

/* USA boot 0x01EBE5D8, 228 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceOpen(const unsigned char *path, int flags, ...);
extern const char D_01F26160[];   /* "," */

int func_01EBE5D8(const char *device, const char *partition, const char *mount, int flags)
{
    char path[256];

    strcpy(path, device);
    if ((partition != 0 && strlen(partition) != 0) || (mount != 0 && strlen(mount) != 0)) {
        strcat(path, D_01F26160);
        if (partition != 0 && strlen(partition) != 0)
            strcat(path, partition);
        if (mount != 0 && strlen(mount) != 0) {
            strcat(path, D_01F26160);
            strcat(path, mount);
        }
    }
    return sceOpen((const unsigned char *)path, flags);
}

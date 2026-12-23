/* RAC5 role
 * Symbol: func_01EBE840
 * Name: MountHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Joins the device, the partition name and a second name with
 *   commas and mounts the result at the given mount point with the given
 *   flags. Returns the result.
 * Evidence: hdddrvRegisterDevice stores this address in the mount slot of
 *   the hard disk driver. Empty and missing names are left out. The body calls
 *   strcat with the comma D_01F26160 between the parts and sceMount without
 *   extra arguments.
 * Scope: SCUS_976.15, BOOT 0x01EBE840, one placement
 */

/* USA boot 0x01EBE840, 252 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceMount(const char *mount_point, const char *device,
                    int mode, const void *argument, int argument_size);
extern const char D_01F26160[];   /* "," */

int func_01EBE840(const char *device, const char *partition, const char *mount,
                  const char *path, int flags)
{
    char partition_path[256];

    strcpy(partition_path, device);
    if ((partition != 0 && strlen(partition) != 0) || (mount != 0 && strlen(mount) != 0)) {
        strcat(partition_path, D_01F26160);
        if (partition != 0 && strlen(partition) != 0)
            strcat(partition_path, partition);
        if (mount != 0 && strlen(mount) != 0) {
            strcat(partition_path, D_01F26160);
            strcat(partition_path, mount);
        }
    }
    return sceMount(path, partition_path, flags, 0, 0);
}

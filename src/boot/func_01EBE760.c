/* RAC5 role
 * Symbol: func_01EBE760
 * Name: RemoveHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Removes a partition: joins the device name and the partition
 *   name with a comma and passes the result to the remove call. Returns its
 *   result.
 * Evidence: hdddrvRegisterDevice stores this address in the partition
 *   removal slot of the hard disk driver. The body calls sceRemove. The
 *   separator D_01F26160 is a comma.
 * Scope: SCUS_976.15, BOOT 0x01EBE760, one placement
 */

/* USA boot 0x01EBE760, 100 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceRemove(char *path);
extern const char D_01F26160[];   /* "," */

int func_01EBE760(const char *device, const char *partition)
{
    char path[256];

    strcpy(path, device);
    if (partition != 0 && strlen(partition) != 0) {
        strcat(path, D_01F26160);
        strcat(path, partition);
    }
    return sceRemove(path);
}

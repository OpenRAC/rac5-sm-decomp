/* RAC5 role
 * Symbol: func_01EBE280
 * Name: GetHardDiskStatus
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Fills the status record of the hard disk: name, flags, free
 *   space and a block size of 512. Command 0x4807 tells the state of the
 *   drive: state 0 sets the two low flags and stores the free space, state 1
 *   sets only the first flag, states 2 and 3 set none. Returns 0, also for a
 *   missing drive, or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the status slot of
 *   the hard disk driver. The body calls sceDevctl and hddsvcGetFreeSpace.
 *   What the states 1 to 3 stand for is not shown here. The record holds a
 *   flag word, a free count, a block size and a name of 256 bytes; the flag
 *   names are not known, only which cases set them.
 * Scope: SCUS_976.15, BOOT 0x01EBE280, one placement
 */

/* USA boot 0x01EBE280, 320 bytes. */
typedef struct {
    unsigned int flags;
    unsigned int free_blocks;
    unsigned int block_size;
    char name[256];
} DeviceStatus;

extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int sceDevctl(const char *device, int command, const void *argument,
                     unsigned argument_size, void *output, unsigned output_size);
extern int hddsvcGetFreeSpace(unsigned int *out);
extern const char D_01F260D0[];   /* "hdd0:" */

int func_01EBE280(const char *device, void *status)
{
    DeviceStatus *report = status;
    unsigned int free_sectors;
    int result;

    memset(report, 0, sizeof(*report));
    strcpy(report->name, "Internal Hard Disk Drive (PS2)");
    result = sceDevctl(D_01F260D0, 0x4807, 0, 0, 0, 0);
    if (result < 0) {
        if (result == -0x13)
            return 0;
        return result;
    }
    switch (result) {
    case 3:
        return 0;
    case 2:
        return 0;
    case 1:
        report->flags |= 1;
        return 0;
    case 0:
        report->flags |= 3;
        break;
    }
    result = hddsvcGetFreeSpace(&free_sectors);
    if (result < 0)
        return result;
    report->free_blocks = free_sectors;
    report->block_size = 512;
    return 0;
}

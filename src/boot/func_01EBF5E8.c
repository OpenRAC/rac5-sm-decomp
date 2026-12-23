/* RAC5 role
 * Symbol: func_01EBF5E8
 * Name: GetDiscDeviceStatus
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Fills the status record of the disc device: block size 2048 and,
 *   when the drive is ready, flags, the disc kind as a name and the medium
 *   setting of the library. A third flag is set when the tray request answers
 *   1. Returns 0.
 * Evidence: cdvddrvRegisterDevice stores this address in the status slot of
 *   the disc driver. The body calls sceCdDiskReady, sceCdGetDiskType,
 *   sceCdMmode and sceCdTrayReq and writes the names CD, CDDA and DVD. The
 *   record holds a flag word, a free count, a block size and a name of 256
 *   bytes; the flag names are not known, only which cases set them.
 * Scope: SCUS_976.15, BOOT 0x01EBF5E8, one placement
 */

/* USA boot 0x01EBF5E8, 324 bytes. */
typedef struct {
    unsigned int flags;
    unsigned int free_blocks;
    unsigned int block_size;
    char name[256];
} DeviceStatus;

extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int sceCdDiskReady(int mode);
extern int sceCdGetDiskType(void);
extern int sceCdMmode(int media);
extern int sceCdTrayReq(int request, unsigned int *tray_count);

int func_01EBF5E8(const char *device, void *status)
{
    DeviceStatus *report = status;
    unsigned int tray_count;

    memset(report, 0, sizeof(*report));
    report->free_blocks = 0;
    report->block_size = 0x800;
    if (sceCdDiskReady(1) != 2)
        return 0;
    switch (sceCdGetDiskType()) {
    case 0x12:
        report->flags |= 3;
        strcpy(report->name, "CD");
        sceCdMmode(1);
        break;
    case 0x13:
        report->flags |= 3;
        strcpy(report->name, "CDDA");
        sceCdMmode(1);
        break;
    case 0x14:
        report->flags |= 3;
        strcpy(report->name, "DVD");
        sceCdMmode(2);
        break;
    }
    sceCdTrayReq(2, &tray_count);
    if (tray_count == 1)
        report->flags |= 4;
    return 0;
}

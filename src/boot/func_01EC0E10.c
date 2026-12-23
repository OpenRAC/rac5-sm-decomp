/* RAC5 role
 * Symbol: func_01EC0E10
 * Name: GetHostDeviceStatus
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Fills the status record of the host device: clears it, sets the
 *   two low flags and the name Host computer and leaves the free count and the
 *   block size at 0. Returns 0.
 * Evidence: hostdrvRegisterDevice stores this address in the status slot of
 *   the host driver. The record holds a flag word, a free count, a block size
 *   and a name of 256 bytes; the flag names are not known, only which cases
 *   set them.
 * Scope: SCUS_976.15, BOOT 0x01EC0E10, one placement
 */

/* USA boot 0x01EC0E10, 112 bytes. */
typedef struct {
    unsigned int flags;
    unsigned int free_blocks;
    unsigned int block_size;
    char name[256];
} DeviceStatus;

extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);

int func_01EC0E10(const char *device, void *status)
{
    DeviceStatus *report = status;

    memset(report, 0, sizeof(*report));
    report->flags |= 3;
    report->free_blocks = 0;
    report->block_size = 0;
    strcpy(report->name, "Host computer");
    return 0;
}

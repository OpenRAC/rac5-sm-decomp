/* RAC5 role
 * Symbol: func_01EC0758
 * Name: GetCardDeviceStatus
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Fills the status report of a memory card device. It clears the
 *   report, takes the port and the slot from the third and fourth character of
 *   the device name and asks the card for its type, free clusters and format.
 *   For a formatted or changed card it sets the flags 2 and 4, clears the word
 *   of that port and slot in D_01EFC6C8, writes the name MEMORY CARD slot 1 or
 *   slot 2, sets flag 1, the free clusters and a block size of 1024. Returns 0
 *   in every case, also when the slot does not exist or holds no PS2 card.
 * Evidence: mcdrvRegisterDevices stores this address in the get_status slot
 *   of the memory card driver. The body calls sceMcGetSlotMax, sceMcGetInfo
 *   and sceMcSync and copies the two name strings. Flag 4 follows from the
 *   results -1 and -2 or from a word 1 in D_01EFC6C8; which code writes that 1
 *   is not examined here.
 * Scope: SCUS_976.15, BOOT 0x01EC0758, one placement
 */

/* USA boot 0x01EC0758, 520 bytes. */
typedef struct {
    unsigned int flags;
    unsigned int free_blocks;
    unsigned int block_size;
    char name[256];
} DeviceStatus;

extern int D_01EFC6C8[2][4];   /* one word per port and slot */
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int sceMcGetSlotMax(int port);
extern int sceMcGetInfo(int port, int slot, int *type, int *free_clusters, int *formatted);
extern int sceMcSync(int mode, int *command, int *result);

/* The device name holds the port digit at 2 and the slot digit at 3. */
static inline int *CardState(const char *device)
{
    return (int *)((char *)D_01EFC6C8 + ((device[3] - '0') * sizeof(int) +
                                         (device[2] - '0') * sizeof(D_01EFC6C8[0])));
}

int func_01EC0758(const char *device, void *status)
{
    DeviceStatus *report = status;
    int type;
    int free_clusters;
    int formatted = 0;
    int command;
    int result;
    int *state;

    memset(report, 0, sizeof(*report));
    if (device[3] - '0' > 0) {
        if (sceMcGetSlotMax(device[2] - '0') - 1 < device[3] - '0')
            return 0;
    }
    sceMcGetInfo(device[2] - '0', device[3] - '0', &type, &free_clusters, &formatted);
    sceMcSync(0, &command, &result);
    if (result < -10)
        return 0;
    if (type != 2)
        return 0;
    if (formatted == 1)
        report->flags |= 2;
    if (result == -1 || result == -2 || *(state = CardState(device)) == 1 /* FAKEMATCH: the pointer is set again before it is read; the assignment in the test only decides its register; without it 4 of 130 words differ */)
        report->flags |= 4;
    state = CardState(device);
    *state = 0;
    switch (device[2] - '0') {
    case 0:
        strcpy(report->name, "MEMORY CARD slot 1");
        break;
    case 1:
        strcpy(report->name, "MEMORY CARD slot 2");
        break;
    }
    report->flags |= 1;
    report->free_blocks = free_clusters;
    report->block_size = 1024;
    return 0;
}

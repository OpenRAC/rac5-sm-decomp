/* RAC5 role
 * Symbol: func_01EBEE30
 * Name: InitializeDiscDevice
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Clears the directory and file handles of the disc driver,
 *   forgets the buffered sector, starts the disc library and sets the medium
 *   to CD or DVD from the disc type. Returns 0. Waits until the library
 *   accepts the start.
 * Evidence: cdvddrvRegisterDevice stores this address in the initialize slot
 *   of the disc driver. The body calls sceCdInit, sceCdGetDiskType and
 *   sceCdMmode. Both clears use 96 bytes, so the last two of the eight file
 *   handles stay as they are.
 * Scope: SCUS_976.15, BOOT 0x01EBEE30, one placement
 */

/* USA boot 0x01EBEE30, 200 bytes. */
typedef struct {
    void *entry;
    int position;
    unsigned short in_use;
    unsigned short unassigned_0a;
} CdFileSlot;

typedef struct {
    void *entry;
    unsigned int position;
    int flags;
    unsigned short used;
    unsigned short unassigned_0e;
} DiscFile;

extern CdFileSlot D_01FDAE50[8];
extern DiscFile D_01FDAEB0[8];
extern unsigned int D_01FDB740;   /* the sector in the read buffer */
extern void *memset(void *, int, unsigned int);
extern int sceCdInit(int mode);
extern int sceCdGetDiskType(void);
extern int sceCdMmode(int media);

int func_01EBEE30(const char *device, int arg)
{
    memset(D_01FDAE50, 0, sizeof(D_01FDAE50));
    /* The size is that of the directory table, so the last two files stay. */
    memset(D_01FDAEB0, 0, sizeof(D_01FDAE50));
    D_01FDB740 = 0;
    while (sceCdInit(0) != 1)
        ;
    switch (sceCdGetDiskType()) {
    case 0x12:
        sceCdMmode(1);
        break;
    case 0x13:
        sceCdMmode(1);
        break;
    case 0x14:
        sceCdMmode(2);
        break;
    }
    return 0;
}

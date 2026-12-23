/* RAC5 role
 * Symbol: ps2fioCopyDir
 * Name: ps2fioCopyDir
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Copies a directory tree from one device path to another.
 *   Requires a nonzero buffer size that is a multiple of 4096 and the needed
 *   operations on both devices, creates the destination directory unless the
 *   source path ends in a slash, measures the tree, then copies it. Keeps the
 *   shared copy record current and returns 0 or a negative error: -0x403 for a
 *   bad size, -0x13 for a missing device, -0x30 for a missing operation.
 * Evidence: The boot symbol table names this address. func_01EBB118 returns
 *   the total size stored in sCopyStatus and func_01EBB548 receives both path
 *   copies, both devices, the buffer and its size. The only caller is the
 *   worker thread of the ps2fio request queue. Who reads sCopyStatus is not
 *   established.
 * Scope: SCUS_976.15, BOOT 0x01EBC878, one placement
 */

/* USA boot 0x01EBC878, 504 bytes. sCopyStatus is volatile: this function
 * runs only in the worker thread that asyncInit creates at 0x01EBD308, which
 * writes the record while the other threads run.
 */
typedef struct FioDevice {
    unsigned int reserved00[4];
    int (*open)(const char *, int, int);   /* +0x10 */
    int (*read)(int, void *, int);         /* +0x14 */
    int (*write)(int, void *, int);        /* +0x18 */
    unsigned int reserved1c;
    int (*close)(int);                     /* +0x20 */
    unsigned int reserved24[3];
    int (*mkdir)(const char *, int);       /* +0x30 */
    unsigned int reserved34[5];
    int (*dopen)(const char *);            /* +0x48 */
    int (*dread)(int, void *, int);        /* +0x4C */
    int (*dclose)(int);                    /* +0x50 */
} FioDevice;

typedef struct {
    int active;
    int reserved;
    unsigned long copied;
    unsigned long total;
} CopyStatus;

extern volatile CopyStatus sCopyStatus;   /* 0x01FD41F0 */
extern const char D_01F25FD0[];
extern FioDevice *func_01EBB8C0(const char *path);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int ps2fioMkdir(const char *, int);
extern char *func_01EBAE98(char *path);
extern void func_01EBAF00(char *path, const char *component);
extern long func_01EBB118(char *path, FioDevice *device);
extern int func_01EBB548(char *source, char *destination, FioDevice *source_device,
                         FioDevice *destination_device, void *buffer, int size);

int ps2fioCopyDir(const char *source, const char *destination, void *buffer, int size)
{
    char destination_path[1024];
    char source_path[1024];
    FioDevice *source_device;
    FioDevice *destination_device;
    int result;

    if (size == 0 || (size & 0xFFF) != 0)
        return -0x403;
    source_device = func_01EBB8C0(source);
    if (source_device == 0)
        return -0x13;
    destination_device = func_01EBB8C0(destination);
    if (destination_device == 0)
        return -0x13;
    if (source_device->open == 0 || source_device->read == 0 || source_device->close == 0
        || source_device->dopen == 0 || source_device->dread == 0 || source_device->dclose == 0
        || destination_device->open == 0 || destination_device->write == 0
        || destination_device->close == 0 || destination_device->mkdir == 0)
        return -0x30;
    strcpy(source_path, source);
    strcpy(destination_path, destination);
    if (source_path[strlen(source_path) - 1] == '/') {
        strcat(source_path, D_01F25FD0);
    } else {
        func_01EBAF00(destination_path, func_01EBAE98(source_path));
        result = ps2fioMkdir(destination_path, 0x1FF);
        if (result < 0)
            return result;
    }
    sCopyStatus.copied = 0;
    sCopyStatus.total = func_01EBB118(source_path, source_device);
    sCopyStatus.active = 1;
    result = func_01EBB548(source_path, destination_path, source_device,
                           destination_device, buffer, size);
    if (result < 0) {
        sCopyStatus.active = 0;
        return result;
    }
    sCopyStatus.active = 0;
    return 0;
}

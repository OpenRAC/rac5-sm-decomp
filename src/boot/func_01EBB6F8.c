/* RAC5 role
 * Symbol: func_01EBB6F8
 * Name: CompareDirectoryTrees
 * Kind: descriptive
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Compares two directory trees recursively. Every entry of the
 *   first tree must exist in the second one and files must have the same size.
 *   Returns 0 or a negative error, -1036 for a different size. A path error
 *   leaves the directory open.
 * Evidence: ps2fioVerifyDir calls it with two path copies and both devices.
 *   The body reads the first tree with ps2fioDread and asks the second device
 *   for the status. The recursive call passes the two devices in reversed
 *   order, which only works when they are the same.
 * Scope: SCUS_976.15, BOOT 0x01EBB6F8, one placement
 */

/* USA boot 0x01EBB6F8, 456 bytes. */
typedef struct {
    unsigned int mode;
    unsigned int attributes;
    unsigned int size;
    unsigned char stat_tail[52];
} FileStatus;

typedef struct {
    FileStatus status;
    char name[272];
} FioDirEntry;

typedef struct FioDevice {
    unsigned int fields00[18];
    int (*open_directory)(const char *);
    int (*read_directory)(int, void *, int);
    int (*close_directory)(int);
    int (*get_status)(const char *, void *);
} FioDevice;

typedef struct {
    FioDevice *device;
    short fd;
    short used;
} FioHandle;

extern FioHandle ps2fio_handles[16];
extern const char D_01F25FC8[], D_01F25FD0[];
extern int ps2fioAllocHandle(void);
extern int ps2fioFreeHandle(int);
extern int ps2fioDread(int, void *, int);
extern int ps2fioDclose(int);
extern int strcmp(const char *, const char *);
extern void func_01EBAF00(char *path, const char *component);
extern void func_01EBAF60(char *path);

int func_01EBB6F8(char *path, char *other_path, FioDevice *device, FioDevice *other_device)
{
    FioDirEntry entry;
    FileStatus other_status;
    FioHandle *slot;
    int handle;
    int result;

    handle = ps2fioAllocHandle();
    slot = &ps2fio_handles[handle];
    slot->device = device;
    result = device->open_directory(path);
    if (result < 0) {
        ps2fioFreeHandle(handle);
        return result;
    }
    slot->fd = result;
    while (ps2fioDread(handle, &entry, 1) > 0) {
        if (strcmp(entry.name, D_01F25FC8) == 0)
            continue;
        if (strcmp(entry.name, D_01F25FD0) == 0)
            continue;
        func_01EBAF00(other_path, entry.name);
        func_01EBAF00(path, entry.name);
        result = other_device->get_status(other_path, &other_status);
        if (result < 0)
            return result;
        if ((entry.status.mode & 0xF000) == 0x1000 && (other_status.mode & 0xF000) == 0x1000) {
            result = func_01EBB6F8(path, other_path, other_device, device);
            if (result < 0) {
                ps2fioDclose(handle);
                return result;
            }
        } else if ((entry.status.mode & 0xF000) == 0x2000 &&
                   (other_status.mode & 0xF000) == 0x2000 &&
                   entry.status.size != other_status.size) {
            ps2fioDclose(handle);
            return -0x40C;
        }
        func_01EBAF60(other_path);
        func_01EBAF60(path);
    }
    return ps2fioDclose(handle);
}

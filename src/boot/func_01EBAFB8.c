/* RAC5 role
 * Symbol: func_01EBAFB8
 * Name: RemoveDirectoryContents
 * Kind: descriptive
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Removes everything inside a directory of a device but not the
 *   directory itself. It opens the directory, skips the two entries for the
 *   directory and its parent, calls itself for each subdirectory before it
 *   removes it, and removes every other entry as a file. The path buffer is
 *   extended and shortened for each entry. Returns 0 or the first negative
 *   error code.
 * Evidence: ps2fioDread returns the entries and bits 0xF000 of the mode mark
 *   a directory, as in the routine that adds up the sizes of a directory.
 *   func_01EBAF00 appends the entry name and func_01EBAF60 removes it.
 *   ps2fioRemoveDir calls this address before it removes the directory.
 * Scope: SCUS_976.15, BOOT 0x01EBAFB8, one placement
 */

/* USA boot 0x01EBAFB8, 348 bytes. */
typedef struct FioDevice {
    unsigned int reserved00[9];
    int (*remove_file)(char *);                 /* +0x24 */
    int (*remove_directory)(char *);            /* +0x28 */
    unsigned int reserved2c[7];
    int (*open_directory)(const char *);        /* +0x48 */
    int (*read_directory)(int, void *, int);    /* +0x4C */
    int (*close_directory)(int);                /* +0x50 */
} FioDevice;

typedef struct {
    FioDevice *device;
    short fd;
    short used;
} FioHandle;

typedef struct {
    unsigned int mode;
    unsigned int attributes;
    unsigned int size;
    unsigned char rest[52];
    char name[272];
} FioDirEntry;

extern FioHandle ps2fio_handles[16];
extern const char D_01F25FC8[], D_01F25FD0[];   /* ".." and "." */
extern int ps2fioAllocHandle(void);
extern int ps2fioFreeHandle(int);
extern int ps2fioDread(int, void *, int);
extern int ps2fioDclose(int);
extern int strcmp(const char *, const char *);
extern void func_01EBAF00(char *, const char *);
extern void func_01EBAF60(char *);

int func_01EBAFB8(char *path, FioDevice *device)
{
    FioDirEntry entry;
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
        if (strcmp(entry.name, D_01F25FC8) != 0 && strcmp(entry.name, D_01F25FD0) != 0) {
            func_01EBAF00(path, entry.name);
            if ((entry.mode & 0xF000) == 0x1000) {
                result = func_01EBAFB8(path, device);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
                result = device->remove_directory(path);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
            } else {
                result = device->remove_file(path);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
            }
            func_01EBAF60(path);
        }
    }
    result = ps2fioDclose(handle);
    if (result < 0)
        return result;
    return 0;
}

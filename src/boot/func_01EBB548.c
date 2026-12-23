/* RAC5 role
 * Symbol: func_01EBB548
 * Name: CopyDirectoryEntries
 * Kind: descriptive
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Copies all entries of a source directory into an existing
 *   destination directory. For each entry it extends both path buffers with
 *   the name, creates a directory and calls itself for a subdirectory, or
 *   copies a file, and then shortens both paths again. Returns the first
 *   negative error code, otherwise the result of closing the source directory.
 * Evidence: ps2fioCopyDir calls this address after it creates the
 *   destination. ps2fioMkdir creates the subdirectories and func_01EBB290
 *   copies the files with the same devices, buffer and chunk size.
 * Scope: SCUS_976.15, BOOT 0x01EBB548, one placement
 */

/* USA boot 0x01EBB548, 432 bytes. */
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
extern int ps2fioMkdir(const char *, int);
extern int strcmp(const char *, const char *);
extern void func_01EBAF00(char *, const char *);
extern void func_01EBAF60(char *);
extern int func_01EBB290(const char *source, const char *destination,
                         FioDevice *reader, FioDevice *writer, void *buffer, int chunk_size);

int func_01EBB548(char *source, char *destination, FioDevice *source_device,
                  FioDevice *destination_device, void *buffer, int size)
{
    FioDirEntry entry;
    FioHandle *slot;
    int handle;
    int result;

    handle = ps2fioAllocHandle();
    slot = &ps2fio_handles[handle];
    slot->device = source_device;
    result = source_device->open_directory(source);
    if (result < 0) {
        ps2fioFreeHandle(handle);
        return result;
    }
    slot->fd = result;
    while (ps2fioDread(handle, &entry, 1) > 0) {
        if (strcmp(entry.name, D_01F25FC8) != 0 && strcmp(entry.name, D_01F25FD0) != 0) {
            func_01EBAF00(source, entry.name);
            func_01EBAF00(destination, entry.name);
            if ((entry.mode & 0xF000) == 0x1000) {
                result = ps2fioMkdir(destination, 0x1FF);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
                result = func_01EBB548(source, destination, source_device,
                                       destination_device, buffer, size);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
            } else {
                result = func_01EBB290(source, destination, source_device,
                                       destination_device, buffer, size);
                if (result < 0) {
                    ps2fioDclose(handle);
                    return result;
                }
            }
            func_01EBAF60(source);
            func_01EBAF60(destination);
        }
    }
    return ps2fioDclose(handle);
}

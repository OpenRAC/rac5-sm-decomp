typedef struct FioDevice {
    unsigned int fields00[9];
    int (*remove_file)(char *);
    int (*remove_directory)(char *);
    unsigned int fields2c[7];
    int (*open_directory)(const char *);
    int (*read_directory)(int, void *, int);
    int (*close_directory)(int);
} FioDevice;

typedef struct {
    FioDevice *device;
    short fd;
    short used;
} FioHandle;

typedef struct {
    unsigned int mode;
    unsigned int field04;
    unsigned int size;
    unsigned char stat_tail[52];
    char name[272];
} FioDirEntry;

extern FioHandle ps2fio_handles[16];
extern const char D_01F25FC8[], D_01F25FD0[];
extern int ps2fioAllocHandle(void);
extern int ps2fioFreeHandle(int);
extern int ps2fioDread(int, void *, int);
extern int ps2fioDclose(int);
extern int strcmp(const char *, const char *);
extern void func_01EBAF00(char *, const char *);
extern void func_01EBAF60(char *);

/* Sum file sizes recursively. A failed subtree returns before closing this handle. */
long func_01EBB118(char *path, FioDevice *device)
{
    FioDirEntry entry;
    long total = 0;
    int handle;
    int opened;
    long result;
    FioHandle *slot;

    if (device->open_directory == 0 || device->read_directory == 0 ||
        device->close_directory == 0)
        return -0x30;
    handle = ps2fioAllocHandle();
    opened = device->open_directory(path);
    if (opened < 0) {
        ps2fioFreeHandle(handle);
        return opened;
    }
    slot = &ps2fio_handles[handle];
    slot->fd = opened;
    slot->device = device;
    while (ps2fioDread(handle, &entry, 1) > 0) {
        func_01EBAF00(path, entry.name);
        if ((entry.mode & 0xf000) == 0x1000) {
            if (strcmp(entry.name, D_01F25FC8) != 0 &&
                strcmp(entry.name, D_01F25FD0) != 0) {
                long bytes = func_01EBB118(path, device);
                if (bytes < 0)
                    return bytes;
                total += bytes;
            }
        } else {
            total += entry.size;
        }
        func_01EBAF60(path);
    }
    result = ps2fioDclose(handle);
    return result < 0 ? result : total;
}

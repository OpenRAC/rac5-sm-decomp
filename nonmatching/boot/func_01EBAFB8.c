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
extern void ps2fioFreeHandle(int);
extern int ps2fioDread(int, void *, int);
extern int ps2fioDclose(int);
extern int strcmp(const char *, const char *);
extern void func_1EBAF00(char *, const char *);
extern void func_1EBAF60(char *);

/* Remove the directory contents, leaving removal of the root to the caller. */
int func_01EBAFB8(char *path, FioDevice *device)
{
    FioDirEntry entry;
    int handle = ps2fioAllocHandle();
    FioHandle *slot = &ps2fio_handles[handle];
    int result;

    slot->device = device;
    result = device->open_directory(path);
    if (result < 0) {
        ps2fioFreeHandle(handle);
        return result;
    }
    slot->fd = result;
    while (ps2fioDread(handle, &entry, 1) > 0) {
        if (strcmp(entry.name, D_01F25FC8) == 0 ||
            strcmp(entry.name, D_01F25FD0) == 0)
            continue;

        func_1EBAF00(path, entry.name);
        if ((entry.mode & 0xf000) == 0x1000) {
            result = func_01EBAFB8(path, device);
            if (result < 0)
                goto failed;
            result = device->remove_directory(path);
        } else {
            result = device->remove_file(path);
        }
        if (result < 0)
            goto failed;
        func_1EBAF60(path);
    }
    result = ps2fioDclose(handle);
    return result < 0 ? result : 0;

failed:
    ps2fioDclose(handle);
    return result;
}

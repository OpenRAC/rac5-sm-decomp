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

extern int ps2fioMkdir(const char *, int);
extern int func_1EBB290(char *, char *, FioDevice *, FioDevice *, int, int);

/* Copy the entries of a directory into an existing destination directory. */
int func_01EBB548(char *source, char *destination, FioDevice *source_device,
                   FioDevice *destination_device, int option, int size)
{
    FioDirEntry entry;
    int handle = ps2fioAllocHandle();
    FioHandle *slot = &ps2fio_handles[handle];
    int result;

    slot->device = source_device;
    result = source_device->open_directory(source);
    if (result < 0) {
        ps2fioFreeHandle(handle);
        return result;
    }
    slot->fd = result;
    while (ps2fioDread(handle, &entry, 1) > 0) {
        if (strcmp(entry.name, D_01F25FC8) == 0 ||
            strcmp(entry.name, D_01F25FD0) == 0)
            continue;

        func_1EBAF00(source, entry.name);
        func_1EBAF00(destination, entry.name);
        if ((entry.mode & 0xf000) == 0x1000) {
            result = ps2fioMkdir(destination, 0777);
            if (result < 0)
                goto failed;
            result = func_01EBB548(source, destination, source_device,
                                   destination_device, option, size);
        } else {
            result = func_1EBB290(source, destination, source_device,
                                   destination_device, option, size);
        }
        if (result < 0)
            goto failed;
        func_1EBAF60(source);
        func_1EBAF60(destination);
    }
    return ps2fioDclose(handle);

failed:
    ps2fioDclose(handle);
    return result;
}

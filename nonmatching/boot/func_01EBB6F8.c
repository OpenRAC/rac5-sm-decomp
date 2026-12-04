/*
 * Isolated SN link, prodg2953 (-O2 -G0). 440 bytes for a 456-byte body.
 * 110 differing words, first at +0x0.
 * Confirm each directory record extent and the live handles on the
 * distinct recursive cleanup paths.
 */
/* USA boot: recursively verify two directory trees through file-I/O methods. */
typedef struct {
    unsigned int mode;
    unsigned int attributes;
    unsigned int size;
    unsigned char rest[52];
} FileStatus;

typedef struct {
    FileStatus status;
    char name[256];
    void *private_data;
} DirectoryEntry;

typedef struct FileDevice {
    unsigned int reserved[18];
    int (*dopen)(const char *);
    int (*dread)(int, void *, int);
    int (*dclose)(int);
    int (*getstat)(const char *, FileStatus *);
} FileDevice;

typedef struct {
    FileDevice *device;
    short fd;
    short used;
} FileHandle;

extern FileHandle ps2fio_handles[16];
extern int ps2fioAllocHandle(void);
extern void ps2fioFreeHandle(int);
extern int ps2fioDread(int, void *, int);
extern int ps2fioDclose(int);
extern int strcmp(const char *, const char *);
extern void func_01EBAF00(char *, const char *);
extern void func_01EBAF60(char *);
extern const char D_01F25FC8[], D_01F25FD0[];

int func_01EBB6F8(char *left, char *right, FileDevice *left_device, FileDevice *right_device)
{
    DirectoryEntry entry;
    FileStatus other;
    int index, result;
    FileHandle *handle;

    index = ps2fioAllocHandle();
    handle = &ps2fio_handles[index];
    handle->device = left_device;
    result = left_device->dopen(left);
    if (result < 0) {
        ps2fioFreeHandle(index);
        return result;
    }
    handle->fd = result;

    while (ps2fioDread(index, &entry, 1) > 0) {
        unsigned int type;
        if (strcmp(entry.name, D_01F25FC8) == 0 || strcmp(entry.name, D_01F25FD0) == 0)
            continue;
        func_01EBAF00(right, entry.name);
        func_01EBAF00(left, entry.name);
        result = right_device->getstat(right, &other);
        if (result < 0)
            return result;

        type = entry.status.mode & 0xf000;
        if (type == 0x1000 && (other.mode & 0xf000) == 0x1000) {
            /* The retail recursion exchanges device arguments, with paths unchanged. */
            result = func_01EBB6F8(left, right, right_device, left_device);
            if (result < 0) {
                ps2fioDclose(index);
                return result;
            }
        } else if (type == 0x2000 && (other.mode & 0xf000) == 0x2000
                                && entry.status.size != other.size) {
            ps2fioDclose(index);
            return -1036;
        }
        func_01EBAF60(right);
        func_01EBAF60(left);
    }
    return ps2fioDclose(index);
}

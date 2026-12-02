/* USA boot HDD registration. The ProDG isolated link is 488 of 500
 * bytes with its first difference at +0x24. Revisit address materialization
 * after checking the dispatch types and other boot registration routines. */
typedef struct fio_dev_s fio_dev_t;

struct fio_dev_s {
    int (*probe)(const char *);
    int (*initialize)(const char *, const char *);
    int (*shutdown)(const char *);
    int (*device_status)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    int (*write)(int, const void *, int);
    long long (*seek)(int, long long, int);
    int (*close)(unsigned int);
    int (*remove)(char *);
    int (*rmdir)(char *);
    int (*rename)(const char *, const char *);
    int (*mkdir)(char *, int);
    int (*format_device)(const char *);
    unsigned char opaque_38[0xC];
    int (*sync)(const char *);
    int (*dopen)(const char *);
    int (*dread)(int, void *, int);
    int (*dclose)(int);
    int (*getstat)(const char *, void *);
    int (*chstat)(const char *, void *, int);
    int (*create_partition)(const char *, const char *, const char *, int, int);
    int (*extend_partition)(const char *, const char *, int, int);
    int (*remove_partition)(const char *, const char *);
    int (*format_partition)(const char *, const char *, int, int);
    int (*unmount_partition)(const char *);
    int (*mount_partition)(const char *, const char *, const char *, const char *, int);
    int (*open_partition)(const char *, const char *, const char *, int);
    int (*read_partition)(int, void *, int);
    int (*write_partition)(int, const void *, int);
    int (*seek_partition)(int, int, int);
    int (*close_partition)(unsigned int);
    int (*free_space)(const char *, int *, int *);
    unsigned char opaque_8c[0x40];
    fio_dev_t *next;
};

typedef char FioDevice_size[sizeof(fio_dev_t) == 0xD0 ? 1 : -1];

extern fio_dev_t D_01FD8C80;
extern void *memset(void *address, int value, unsigned int size);
extern int ps2fioRegisterDevice(fio_dev_t *device);

extern int func_01EBDED0(const char *path);
extern int func_01EBDF80(const char *device, const char *module_dir);
extern int func_01EBE1F8(const char *device);
extern int func_01EBE280(const char *device, void *status);
extern int func_01EBE3C0(const char *path, int flags, int mode);
extern long long func_01EBE3E0(int fd, long long offset, int origin);
extern int func_01EBE400(int fd, int offset, int origin);
extern int func_01EBE420(const char *device);
extern int func_01EBE448(const char *device, const char *partition, int option, int flags);
extern int func_01EBE508(const char *device, const char *partition,
                          const char *options, int size, int flags);
extern int func_01EBE5D8(const char *device, const char *partition, const char *mount, int flags);
extern int func_01EBE6C0(const char *device, const char *partition, int size, int option);
extern int func_01EBE760(const char *device, const char *partition);
extern int func_01EBE7C8(const char *device, int *free_space, int *total_space);
extern int func_01EBE840(const char *device, const char *partition,
                          const char *mount, const char *path, int flags);
extern int func_01EBE940(const char *device);
extern int func_01EBE960(const char *path, void *stat);
extern int func_01EBE980(const char *path, void *stat, int mask);
extern int func_01EBE9A0(const char *device);
extern int func_01EBE9C0(int fd, void *entry, int size);
extern int sceRead(int fd, void *buffer, int size);
extern int sceWrite(int fd, const void *buffer, int size);
extern int sceClose(unsigned int fd);
extern int sceRemove(char *path);
extern int sceRmdir(char *path);
extern int sceRename(const char *old_path, const char *new_path);
extern int sceMkdir(char *path, int mode);
extern int sceDopen(const char *path);
extern int sceDclose(int fd);

void hdddrvRegisterDevice(void)
{
    fio_dev_t *driver = &D_01FD8C80;

    memset(driver, 0, sizeof(*driver));
    driver->probe = func_01EBDED0;
    driver->create_partition = func_01EBE508;
    driver->remove_partition = func_01EBE760;
    driver->mount_partition = func_01EBE840;
    driver->format_partition = func_01EBE448;
    driver->free_space = func_01EBE7C8;
    driver->open_partition = func_01EBE5D8;
    driver->mkdir = sceMkdir;
    driver->remove = sceRemove;
    driver->initialize = func_01EBDF80;
    driver->shutdown = func_01EBE1F8;
    driver->sync = func_01EBE9A0;
    driver->getstat = func_01EBE960;
    driver->chstat = func_01EBE980;
    driver->format_device = func_01EBE420;
    driver->dopen = sceDopen;
    driver->dread = func_01EBE9C0;
    driver->dclose = sceDclose;
    driver->device_status = func_01EBE280;
    driver->extend_partition = func_01EBE6C0;
    driver->seek_partition = func_01EBE400;
    driver->unmount_partition = func_01EBE940;
    driver->open = func_01EBE3C0;
    driver->seek = func_01EBE3E0;
    driver->read = sceRead;
    driver->write = sceWrite;
    driver->rmdir = sceRmdir;
    driver->rename = sceRename;
    driver->read_partition = sceRead;
    driver->write_partition = sceWrite;
    driver->close = sceClose;
    driver->close_partition = sceClose;
    ps2fioRegisterDevice(driver);
}

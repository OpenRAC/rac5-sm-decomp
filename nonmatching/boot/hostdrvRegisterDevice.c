/*
 * USA SCUS_976.15, 0x01EC1018..0x01EC1188.
 * Clear and register the host descriptor. Both removal slots use sceRemove.
 * ProDG 2.95.3 and the pinned GNU assembler link 368 bytes with 47
 * differing words, starting at +0x44. Review address lifetimes and the
 * shared descriptor ABI before revisiting the post-memset schedule.
 */
typedef struct fio_dev_s fio_dev_t;

typedef struct {
    int (*matches_path)(const char *);
    int (*initialize)(const char *, int);
    int (*shutdown)(const char *);
    int (*get_status)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    int (*write)(int, const void *, int);
    long (*seek)(int, long, int);
    int (*close)(unsigned int);
    int (*unlink)(char *);
    int (*rmdir)(char *);
    int (*rename)(const char *, const char *);
    int (*mkdir)(char *, int);
    unsigned int unassigned_34[5];
    int (*dopen)(const char *);
    int (*dread)(int, void *, int);
    int (*dclose)(int);
    int (*get_stat)(unsigned char *, void *);
    unsigned int unassigned_58[15];
    int (*load_module)(char *, int, char *);
    int (*load_start_module)(char *, int, char *, int *);
    int (*reboot_iop)(const char *);
    int (*load_exec)(const char *, int, char **);
    unsigned int unassigned_a4[10];
    fio_dev_t *next;
} HostDriver;

typedef char HostDriverSize[sizeof(HostDriver) == 0xd0 ? 1 : -1];

extern HostDriver D_01FDBB10;
extern void *memset(void *, int, unsigned int);
extern int ps2fioRegisterDevice(fio_dev_t *driver);
extern int func_01EC0E80(const char *path);
extern int func_01EC0E00(const char *device, int arg);
extern int func_01EC0E08(const char *device);
extern int func_01EC0E10(const char *device, void *status);
extern int func_01EC0F78(const char *path, int flags, int mode);
extern long func_01EC0F40(int fd, long offset, int whence);
extern int func_01EC0EA8(int fd, void *entries, int count);
extern int func_01EC0F20(unsigned char *path, void *stat);
extern int func_01EC0F98(char *path, int arglen, char *args);
extern int func_01EC0FB8(char *path, int arglen, char *args, int *result);
extern int func_01EC0FD8(const char *image);
extern int func_01EC0FF8(const char *path, int argc, char **argv);
extern int sceClose(unsigned int fd);
extern int sceRead(int fd, void *dst, int size);
extern int sceWrite(int fd, const void *src, int size);
extern int sceRemove(char *path);
extern int sceMkdir(char *path, int mode);
extern int sceRename(const char *old_path, const char *new_path);
extern int sceDopen(const char *path);
extern int sceDclose(int fd);

void hostdrvRegisterDevice(void)
{
    HostDriver *driver = &D_01FDBB10;

    memset(driver, 0, sizeof(*driver));
    driver->matches_path = func_01EC0E80;
    driver->initialize = func_01EC0E00;
    driver->shutdown = func_01EC0E08;
    driver->get_status = func_01EC0E10;
    driver->open = func_01EC0F78;
    driver->read = sceRead;
    driver->write = sceWrite;
    driver->seek = func_01EC0F40;
    driver->close = sceClose;
    driver->unlink = sceRemove;
    driver->rmdir = sceRemove;
    driver->rename = sceRename;
    driver->mkdir = sceMkdir;
    driver->dopen = sceDopen;
    driver->dread = func_01EC0EA8;
    driver->dclose = sceDclose;
    driver->get_stat = func_01EC0F20;
    driver->load_module = func_01EC0F98;
    driver->load_start_module = func_01EC0FB8;
    driver->reboot_iop = func_01EC0FD8;
    driver->load_exec = func_01EC0FF8;
    ps2fioRegisterDevice((fio_dev_t *)driver);
}

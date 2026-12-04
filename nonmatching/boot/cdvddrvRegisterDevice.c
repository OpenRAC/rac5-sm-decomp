/*
 * USA SCUS_976.15, 0x01EBF970..0x01EBFAB4.
 * Clear the 0xd0-byte descriptor, install the CD/DVD operations, and
 * register it. Unset operations remain null before registration.
 * ProDG 2.95.3 and the pinned GNU assembler link 324 bytes with 54
 * differing words, starting at +0x3c. Reopen when a callback-address
 * lifetime explains the different register allocation after memset.
 */
typedef struct fio_dev_s fio_dev_t;

typedef struct {
    int (*matches_path)(const char *);
    int (*initialize)(const char *, int);
    int (*shutdown)(const char *);
    int (*get_status)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    unsigned int unassigned_18;
    long (*seek)(int, long, int);
    int (*close)(int);
    unsigned int unassigned_24[9];
    int (*dopen)(const char *);
    int (*dread)(int, void *, int);
    int (*dclose)(int);
    int (*get_stat)(const char *, void *);
    unsigned int unassigned_58[13];
    int (*build_filesystem)(int, int);
    int (*free_filesystem)(void);
    int (*load_module)(char *, int, char *);
    int (*load_start_module)(char *, int, char *, int *);
    int (*reboot_iop)(const char *);
    int (*load_exec)(const char *, int, char **);
    unsigned int unassigned_a4[10];
    fio_dev_t *next;
} CdvdDriver;

typedef char CdvdDriverSize[sizeof(CdvdDriver) == 0xd0 ? 1 : -1];

extern CdvdDriver D_01FDAD80;
extern void *memset(void *, int, unsigned int);
extern int ps2fioRegisterDevice(fio_dev_t *driver);
extern int func_01EBF948(const char *path);
extern int func_01EBEE30(const char *device, int arg);
extern int func_01EBEEF8(const char *device);
extern int func_01EBF5E8(const char *device, void *status);
extern int func_01EBF238(const char *path, int flags, int mode);
extern int func_01EBF2D8(int fd, void *dst, int size);
extern long func_01EBF4D0(int fd, long offset, int whence);
extern int func_01EBF4B0(int fd);
extern int func_01EBEF00(const char *path);
extern int func_01EBEFB8(int fd, void *entries, int count);
extern int func_01EBF150(int fd);
extern int func_01EBF1A8(const char *path, void *stat);
extern int func_01EBF730(int sectors, int entries);
extern int func_01EBF790(void);
extern int func_01EBF7B0(char *path, int arglen, char *args);
extern int func_01EBF818(char *path, int arglen, char *args, int *result);
extern int func_01EBF890(const char *image);
extern int func_01EBF8D8(const char *path, int argc, char **argv);

void cdvddrvRegisterDevice(void)
{
    CdvdDriver *driver = &D_01FDAD80;

    memset(driver, 0, sizeof(*driver));
    driver->matches_path = func_01EBF948;
    driver->initialize = func_01EBEE30;
    driver->shutdown = func_01EBEEF8;
    driver->get_stat = func_01EBF1A8;
    driver->get_status = func_01EBF5E8;
    driver->dopen = func_01EBEF00;
    driver->dread = func_01EBEFB8;
    driver->dclose = func_01EBF150;
    driver->open = func_01EBF238;
    driver->read = func_01EBF2D8;
    driver->close = func_01EBF4B0;
    driver->seek = func_01EBF4D0;
    driver->build_filesystem = func_01EBF730;
    driver->free_filesystem = func_01EBF790;
    driver->load_module = func_01EBF7B0;
    driver->load_start_module = func_01EBF818;
    driver->reboot_iop = func_01EBF890;
    driver->load_exec = func_01EBF8D8;
    ps2fioRegisterDevice((fio_dev_t *)driver);
}

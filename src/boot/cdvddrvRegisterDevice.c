/* RAC5 role
 * Symbol: cdvddrvRegisterDevice
 * Name: cdvddrvRegisterDevice
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Clears the 208-byte operation table of the CD/DVD device, fills
 *   in its path test, start, stop, status, directory, file, cached file
 *   system, module loading, reboot and execute operations, and adds the table
 *   to the device list. Operations the disc does not support stay 0.
 * Evidence: The boot symbol table names this address. ps2fioRegisterDevice
 *   puts the table on the list, and ps2fio functions call the same offsets for
 *   initialize, read, lseek and the module operations. The names of the
 *   operations follow those callers; the code of the 18 targets was not
 *   checked here.
 * Scope: SCUS_976.15, BOOT 0x01EBF970, one placement
 */

/* USA boot 0x01EBF970, 324 bytes. */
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
    memset(&D_01FDAD80, 0, sizeof(D_01FDAD80));
    D_01FDAD80.initialize = func_01EBEE30;
    D_01FDAD80.shutdown = func_01EBEEF8;
    D_01FDAD80.matches_path = func_01EBF948;
    D_01FDAD80.get_stat = func_01EBF1A8;
    D_01FDAD80.get_status = func_01EBF5E8;
    D_01FDAD80.dopen = func_01EBEF00;
    D_01FDAD80.dread = func_01EBEFB8;
    D_01FDAD80.dclose = func_01EBF150;
    D_01FDAD80.open = func_01EBF238;
    D_01FDAD80.read = func_01EBF2D8;
    D_01FDAD80.close = func_01EBF4B0;
    D_01FDAD80.seek = func_01EBF4D0;
    D_01FDAD80.build_filesystem = func_01EBF730;
    D_01FDAD80.free_filesystem = func_01EBF790;
    D_01FDAD80.load_module = func_01EBF7B0;
    D_01FDAD80.load_start_module = func_01EBF818;
    D_01FDAD80.reboot_iop = func_01EBF890;
    D_01FDAD80.load_exec = func_01EBF8D8;
    ps2fioRegisterDevice((fio_dev_t *)&D_01FDAD80);
}

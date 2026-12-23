/* RAC5 role
 * Symbol: hostdrvRegisterDevice
 * Name: hostdrvRegisterDevice
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Clears the 0xD0 byte descriptor of the host device and fills its
 *   table of operations: path test, status, open, read, write, seek, directory
 *   access, rename, removal, module loading and IOP reboot. Files and
 *   directories are both removed with sceRemove. Then it registers the
 *   descriptor with the file layer.
 * Evidence: The boot symbol table names this address. The table takes
 *   sceClose, sceRead, sceWrite, sceMkdir, sceRename, sceDopen and sceDclose
 *   directly, and ps2fioRegisterDevice links the descriptor into the device
 *   list. ps2fioInit calls this function.
 * Scope: SCUS_976.15, BOOT 0x01EC1018, one placement
 */

/* USA boot 0x01EC1018, 368 bytes. */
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
    memset(&D_01FDBB10, 0, sizeof(D_01FDBB10));
    D_01FDBB10.initialize = func_01EC0E00;
    D_01FDBB10.shutdown = func_01EC0E08;
    D_01FDBB10.matches_path = func_01EC0E80;
    D_01FDBB10.get_status = func_01EC0E10;
    D_01FDBB10.close = sceClose;
    D_01FDBB10.get_stat = func_01EC0F20;
    D_01FDBB10.seek = func_01EC0F40;
    D_01FDBB10.mkdir = sceMkdir;
    D_01FDBB10.open = func_01EC0F78;
    D_01FDBB10.rename = sceRename;
    D_01FDBB10.unlink = sceRemove;
    D_01FDBB10.rmdir = sceRemove;
    D_01FDBB10.read = sceRead;
    D_01FDBB10.write = sceWrite;
    D_01FDBB10.dopen = sceDopen;
    D_01FDBB10.dread = func_01EC0EA8;
    D_01FDBB10.dclose = sceDclose;
    D_01FDBB10.load_module = func_01EC0F98;
    D_01FDBB10.load_start_module = func_01EC0FB8;
    D_01FDBB10.reboot_iop = func_01EC0FD8;
    D_01FDBB10.load_exec = func_01EC0FF8;
    ps2fioRegisterDevice((fio_dev_t *)&D_01FDBB10);
}

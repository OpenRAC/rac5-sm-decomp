/* RAC5 role
 * Symbol: hdddrvRegisterDevice
 * Name: hdddrvRegisterDevice
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Clears the driver record of the hard disk, fills in its 32
 *   operations and adds the record to the list of file system devices. It
 *   takes no parameters and returns nothing.
 * Evidence: The boot symbol table names this address, and ps2fioInit calls
 *   it beside the CD, host and memory card registrations. ps2fioRegisterDevice
 *   receives D_01FD8C80. The slot names follow the ps2fio functions that call
 *   each offset; sceRead, sceWrite and sceClose serve both the file and the
 *   partition slots.
 * Scope: SCUS_976.15, BOOT 0x01EBEA38, one placement
 */

/* USA boot 0x01EBEA38, 500 bytes. */
typedef struct fio_dev_s fio_dev_t;

struct fio_dev_s {
    int (*probe)(const char *);
    int (*initialize)(const char *, const char *);
    int (*shutdown)(const char *);
    int (*device_status)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    int (*write)(int, const void *, int);
    long (*seek)(int, long, int);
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

extern fio_dev_t D_01FD8C80;   /* the hard disk driver */
extern void *memset(void *address, int value, unsigned int size);
extern int ps2fioRegisterDevice(fio_dev_t *device);

extern int func_01EBDED0(const char *path);
extern int func_01EBDF80(const char *device, const char *module_dir);
extern int func_01EBE1F8(const char *device);
extern int func_01EBE280(const char *device, void *status);
extern int func_01EBE3C0(const char *path, int flags, int mode);
extern long func_01EBE3E0(int fd, long offset, int origin);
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
    memset(&D_01FD8C80, 0, sizeof(D_01FD8C80));
    D_01FD8C80.initialize = func_01EBDF80;
    D_01FD8C80.shutdown = func_01EBE1F8;
    D_01FD8C80.probe = func_01EBDED0;
    D_01FD8C80.sync = func_01EBE9A0;
    D_01FD8C80.getstat = func_01EBE960;
    D_01FD8C80.chstat = func_01EBE980;
    D_01FD8C80.format_device = func_01EBE420;
    D_01FD8C80.dopen = sceDopen;
    D_01FD8C80.dread = func_01EBE9C0;
    D_01FD8C80.dclose = sceDclose;
    D_01FD8C80.device_status = func_01EBE280;
    D_01FD8C80.extend_partition = func_01EBE6C0;
    D_01FD8C80.create_partition = func_01EBE508;
    D_01FD8C80.remove_partition = func_01EBE760;
    D_01FD8C80.mount_partition = func_01EBE840;
    D_01FD8C80.format_partition = func_01EBE448;
    D_01FD8C80.free_space = func_01EBE7C8;
    D_01FD8C80.open_partition = func_01EBE5D8;
    D_01FD8C80.read_partition = sceRead;
    D_01FD8C80.write_partition = sceWrite;
    D_01FD8C80.seek_partition = func_01EBE400;
    D_01FD8C80.close_partition = sceClose;
    D_01FD8C80.unmount_partition = func_01EBE940;
    D_01FD8C80.open = func_01EBE3C0;
    D_01FD8C80.close = sceClose;
    D_01FD8C80.seek = func_01EBE3E0;
    D_01FD8C80.read = sceRead;
    D_01FD8C80.write = sceWrite;
    D_01FD8C80.mkdir = sceMkdir;
    D_01FD8C80.remove = sceRemove;
    D_01FD8C80.rmdir = sceRmdir;
    D_01FD8C80.rename = sceRename;
    ps2fioRegisterDevice(&D_01FD8C80);
}

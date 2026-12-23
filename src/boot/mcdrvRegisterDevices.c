/* RAC5 role
 * Symbol: mcdrvRegisterDevices
 * Name: mcdrvRegisterDevices
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Clears the operation table of the memory card device, fills in
 *   its functions for paths, files, directories, formatting and status, and
 *   registers the table with the file layer. File removal and directory
 *   removal share one function.
 * Evidence: The boot symbol table names this address and the table
 *   sMcdrvDevDesc. ps2fioInit calls it and ps2fioRegisterDevice adds the table
 *   to the driver list. The slot meanings follow from the memory card library
 *   calls inside the functions and from the ps2fio wrappers that read the same
 *   offsets.
 * Scope: SCUS_976.15, BOOT 0x01EC0CA0, one placement
 */

/* USA boot 0x01EC0CA0, 348 bytes. */
typedef struct fio_dev_s fio_dev_t;

typedef struct {
    int (*matches_path)(const char *);
    int (*initialize)(const char *, const char *);
    int (*shutdown)(const char *);
    int (*get_status)(const char *, void *);
    int (*open)(const char *, int);
    int (*read)(int, void *, int);
    int (*write)(int, const void *, int);
    int (*seek)(int, long, int);
    int (*close)(int);
    int (*unlink)(const char *);
    int (*rmdir)(const char *);
    int (*rename)(const char *, const char *);
    int (*mkdir)(const char *, int);
    int (*format_device)(const char *);
    int (*unformat_device)(const char *);
    unsigned int unassigned_3c;
    int (*flush)(int);
    unsigned int unassigned_44;
    int (*dopen)(const char *);
    int (*dread)(int, void *, int);
    int (*dclose)(int);
    int (*get_stat)(const char *, void *);
    unsigned int unassigned_58[29];
    fio_dev_t *next;
} CardDriver;

extern CardDriver sMcdrvDevDesc;
extern void *memset(void *, int, unsigned int);
extern int ps2fioRegisterDevice(fio_dev_t *driver);
extern int func_01EC0C48(const char *path);
extern int func_01EBFFD0(const char *device, const char *module_path);
extern int func_01EC0190(const char *device);
extern int func_01EC0258(const char *path, int flags);
extern int func_01EC02D0(int fd, void *dst, int size);
extern int func_01EC0308(int fd, const void *src, int size);
extern int func_01EC0340(int fd);
extern int func_01EC0378(int fd, long offset, int whence);
extern int func_01EC03B0(const char *path);
extern int func_01EC04F8(int fd);
extern int func_01EC0518(int fd, void *entries, int count);
extern int func_01EC0758(const char *device, void *status);
extern int func_01EC0960(const char *path, void *stat);
extern int func_01EC0A48(const char *path);
extern int func_01EC0AB0(const char *old_path, const char *new_path);
extern int func_01EC0B28(const char *path, int mode);
extern int func_01EC0B90(const char *device);
extern int func_01EC0BD0(const char *device);
extern int func_01EC0C10(int fd);

void mcdrvRegisterDevices(void)
{
    memset(&sMcdrvDevDesc, 0, sizeof(sMcdrvDevDesc));
    sMcdrvDevDesc.initialize = func_01EBFFD0;
    sMcdrvDevDesc.shutdown = func_01EC0190;
    sMcdrvDevDesc.matches_path = func_01EC0C48;
    sMcdrvDevDesc.open = func_01EC0258;
    sMcdrvDevDesc.read = func_01EC02D0;
    sMcdrvDevDesc.write = func_01EC0308;
    sMcdrvDevDesc.close = func_01EC0340;
    sMcdrvDevDesc.seek = func_01EC0378;
    sMcdrvDevDesc.dopen = func_01EC03B0;
    sMcdrvDevDesc.dclose = func_01EC04F8;
    sMcdrvDevDesc.dread = func_01EC0518;
    sMcdrvDevDesc.get_status = func_01EC0758;
    sMcdrvDevDesc.get_stat = func_01EC0960;
    sMcdrvDevDesc.rename = func_01EC0AB0;
    sMcdrvDevDesc.unlink = func_01EC0A48;
    sMcdrvDevDesc.rmdir = func_01EC0A48;
    sMcdrvDevDesc.mkdir = func_01EC0B28;
    sMcdrvDevDesc.format_device = func_01EC0B90;
    sMcdrvDevDesc.unformat_device = func_01EC0BD0;
    sMcdrvDevDesc.flush = func_01EC0C10;
    ps2fioRegisterDevice((fio_dev_t *)&sMcdrvDevDesc);
}

/* RAC5 role
 * Symbol: ps2fioCopyFile
 * Name: ps2fioCopyFile
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Copies one file into a directory path through the devices that
 *   own the two paths. Rejects a chunk size that is 0 or not a multiple of
 *   4096, an unknown device and a device without the needed operations;
 *   otherwise sets the shared copy status (bytes copied, total size, active
 *   flag), runs the copy and clears the active flag. Returns 0 or a negative
 *   error code.
 * Evidence: The boot symbol table names this address and sCopyStatus.
 *   func_01EBB8C0 finds the devices, ps2fioGetStat supplies the total size,
 *   func_01EBAE98 and func_01EBAF00 append the file name to the destination,
 *   and func_01EBB290 copies the data. The only caller is the worker thread of
 *   the ps2fio request queue.
 * Scope: SCUS_976.15, BOOT 0x01EBCA70, one placement
 */

/* USA boot 0x01EBCA70, 380 bytes. sCopyStatus is volatile: this function
 * runs only in the worker thread that asyncInit creates at 0x01EBD308, which
 * writes the record while the other threads run.
 */
typedef struct {
    unsigned int mode;
    unsigned int attr;
    unsigned int size;
    unsigned char rest[52];
} fio_stat_t;

typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    int (*recognizes_path)(const char *);
    unsigned int pad04[3];
    int (*open)(const char *, int, int);    /* +0x10 */
    int (*read)(int, void *, int);          /* +0x14 */
    int (*write)(int, void *, int);         /* +0x18 */
    unsigned int pad1C;
    int (*close)(int);                      /* +0x20 */
    unsigned int pad24[12];
    int (*getstat)(const char *, fio_stat_t *);   /* +0x54 */
};

typedef struct {
    int active;
    int reserved;
    unsigned long copied;
    unsigned long total;
} CopyStatus;

extern volatile CopyStatus sCopyStatus;
extern fio_dev_t *func_01EBB8C0(const char *path);
extern char *strcpy(char *, const char *);
extern int ps2fioGetStat(const char *path, fio_stat_t *stat);
extern char *func_01EBAE98(const char *path);
extern void func_01EBAF00(char *path, const char *component);
extern int func_01EBB290(const char *source, const char *destination,
                         fio_dev_t *reader, fio_dev_t *writer, void *buffer, int chunk_size);

int ps2fioCopyFile(const char *source, const char *directory, void *buffer, int size)
{
    char destination[1024];
    fio_stat_t stat;
    fio_dev_t *reader;
    fio_dev_t *writer;
    int r;

    if (size == 0 || (size & 0xFFF) != 0)
        return -0x403;
    reader = func_01EBB8C0(source);
    if (reader == 0)
        return -0x13;
    writer = func_01EBB8C0(directory);
    if (writer == 0)
        return -0x13;
    if (reader->open == 0 || reader->read == 0 || reader->close == 0 || reader->getstat == 0
        || writer->open == 0 || writer->write == 0 || writer->close == 0)
        return -0x30;
    r = ps2fioGetStat(source, &stat);
    if (r < 0)
        return r;
    sCopyStatus.copied = 0;
    sCopyStatus.total = stat.size;
    sCopyStatus.active = 1;
    strcpy(destination, directory);
    func_01EBAF00(destination, func_01EBAE98(source));
    r = func_01EBB290(source, destination, reader, writer, buffer, size);
    if (r < 0) {
        sCopyStatus.active = 0;
        return r;
    }
    sCopyStatus.active = 0;
    return 0;
}

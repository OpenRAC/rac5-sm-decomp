/* RAC5 role
 * Symbol: func_01EBB290
 * Name: CopyFileBetweenDevices
 * Kind: descriptive
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Copies one file from a source device to a destination device in
 *   chunks of the given size through a buffer of the caller. It opens both
 *   files, reads and writes until the source ends and adds every written chunk
 *   to the shared count of copied bytes. Both files are closed on every path.
 *   Returns 0, the error code of the failed device call, -0x407 for a short
 *   write or -0x40D when the copy was interrupted.
 * Evidence: ps2fioCopyFile calls this address with the devices of the two
 *   paths. The calls go through the open, read, write and close entries of the
 *   device records, func_01EBB4D8 reports an interruption, and sCopyStatus is
 *   the record that ps2fioCopyFile prepares.
 * Scope: SCUS_976.15, BOOT 0x01EBB290, one placement
 */

/* USA boot 0x01EBB290, 580 bytes. sCopyStatus and sOpControls are volatile:
 * this code runs in the ps2fio worker thread while other threads run.
 */
typedef struct {
    unsigned int reserved00[4];
    int (*open)(const char *, int, int);    /* +0x10 */
    int (*read)(int, void *, int);          /* +0x14 */
    int (*write)(int, void *, int);         /* +0x18 */
    unsigned int reserved1c;
    int (*close)(int);                      /* +0x20 */
} FileDevice;

typedef struct {
    int interrupted;
    int pause_requested;
    int sleeping_thread;
} OperationControls;

typedef struct {
    int active;
    int reserved;
    unsigned long copied;
    unsigned long total;
} CopyStatus;

extern volatile OperationControls sOpControls;
extern volatile CopyStatus sCopyStatus;
extern int func_01EBB4D8(void);

int func_01EBB290(const char *source, const char *destination,
                  FileDevice *reader, FileDevice *writer, void *buffer, int chunk_size)
{
    int in;
    int out;
    int count;
    int written;

    sOpControls.interrupted = 0;
    sOpControls.pause_requested = 0;
    sOpControls.sleeping_thread = -1;
    if (func_01EBB4D8())
        return -0x40D;
    in = reader->open(source, 1, 0x1B6);
    if (in < 0)
        return in;
    if (func_01EBB4D8()) {
        reader->close(in);
        return -0x40D;
    }
    out = writer->open(destination, 0xA02, 0x1B6);
    if (out < 0) {
        reader->close(in);
        return out;
    }
    if (func_01EBB4D8()) {
        reader->close(in);
        writer->close(out);
        return -0x40D;
    }
    while ((count = reader->read(in, buffer, chunk_size)) > 0) {
        if (func_01EBB4D8()) {
            reader->close(in);
            writer->close(out);
            return -0x40D;
        }
        written = writer->write(out, buffer, count);
        if (written < 0) {
            reader->close(in);
            writer->close(out);
            return written;
        }
        if (written != count) {
            reader->close(in);
            writer->close(out);
            return -0x407;
        }
        if (func_01EBB4D8()) {
            reader->close(in);
            writer->close(out);
            return -0x40D;
        }
        sCopyStatus.copied += written;
    }
    if (count < 0) {
        reader->close(in);
        writer->close(out);
        return count;
    }
    if (func_01EBB4D8()) {
        reader->close(in);
        writer->close(out);
        return -0x40D;
    }
    reader->close(in);
    writer->close(out);
    return 0;
}

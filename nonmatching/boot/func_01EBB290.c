/*
 * Isolated SN link, prodg2953 (-O2 -G0). 464 bytes for a 580-byte body.
 * 125 differing words, first at +0x0.
 * Recover distinct device cleanup paths and handle lifetimes under the
 * same ProDG control.
 */
/* USA boot: copy a file through two device tables and maintain progress. */
typedef struct {
    unsigned int reserved[4];
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    int (*write)(int, void *, int);
    unsigned int seek;
    int (*close)(int);
} FileDevice;

typedef struct {
    int cancel;
    unsigned int interrupt_pending;
    int saved_status;
} CopyControl;

typedef struct {
    int active;
    int reserved;
    unsigned long copied;
    unsigned long total;
} CopyStatus;

extern CopyControl D_01EFC6B0;
extern CopyStatus sCopyStatus;
extern int func_01EBB4D8(void);

int func_01EBB290(const char *source, const char *destination,
                  FileDevice *reader, FileDevice *writer, void *buffer, int chunk_size)
{
    int in, out, read_bytes, written;
    int result;

    D_01EFC6B0.cancel = 0;
    D_01EFC6B0.interrupt_pending = 0;
    D_01EFC6B0.saved_status = -1;
    if (func_01EBB4D8())
        return -1037;

    in = reader->open(source, 1, 438);
    if (in < 0)
        return in;
    if (func_01EBB4D8()) {
        reader->close(in);
        return -1037;
    }
    out = writer->open(destination, 2562, 438);
    if (out < 0) {
        reader->close(in);
        return out;
    }
    if (func_01EBB4D8())
        goto cancelled;

    while ((read_bytes = reader->read(in, buffer, chunk_size)) > 0) {
        if (func_01EBB4D8())
            goto cancelled;
        written = writer->write(out, buffer, read_bytes);
        if (written < 0) {
            result = written;
            goto close_files;
        }
        if (written != read_bytes) {
            result = -1031;
            goto close_files;
        }
        if (func_01EBB4D8())
            goto cancelled;
        sCopyStatus.copied += written;
    }

    if (read_bytes < 0) {
        result = read_bytes;
    } else {
        if (func_01EBB4D8())
            goto cancelled;
        result = 0;
    }
    goto close_files;

cancelled:
    result = -1037;
close_files:
    reader->close(in);
    writer->close(out);
    return result;
}

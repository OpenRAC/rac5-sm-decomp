/* Set up the one-byte stream buffer and the retail seek policy. */
struct _reent;
typedef int (*StreamSeek)(struct _reent *, void *, int, int);

typedef struct {
    unsigned char *cursor;
    int read_count;
    int write_count;
    unsigned short flags;
    short descriptor;
    unsigned char *buffer;
    int buffer_size;
    unsigned char pad18[0x10];
    StreamSeek seek;
    unsigned char pad2c[0x17];
    unsigned char small_buffer[1];
    unsigned char pad44[8];
    unsigned int block_size;
    unsigned char pad50[4];
    struct _reent *owner;
} Stream;

typedef struct {
    unsigned int device;
    unsigned int mode;
    unsigned char remainder[0x68];
} FileStatus;

extern int _fstat_r(struct _reent *owner, int descriptor, void *status);
extern int __sseek(struct _reent *owner, void *cookie, int offset, int mode);

void __smakebuf(Stream *stream) {
    FileStatus status;
    if (stream->flags & 2) {
        stream->cursor = stream->small_buffer;
        stream->buffer = stream->small_buffer;
        stream->buffer_size = 1;
        return;
    }
    if (stream->descriptor >= 0 && _fstat_r(stream->owner, stream->descriptor, &status) >= 0 &&
        (status.mode & 0xF000) == 0x8000 && stream->seek == __sseek) {
        stream->block_size = 0x400;
        stream->flags |= 0x400;
    } else {
        stream->flags |= 0x800;
    }
    stream->cursor = stream->small_buffer;
    stream->buffer_size = 1;
    stream->flags |= 2;
    stream->buffer = stream->small_buffer;
}

/* Install the retail callbacks and reset the selected standard stream. */
struct _reent;
typedef int (*FileRead)(struct _reent *, void *, char *, int);
typedef int (*FileWrite)(struct _reent *, void *, const char *, int);
typedef int (*FileSeek)(struct _reent *, void *, int, int);
typedef int (*FileClose)(struct _reent *, void *);

typedef struct Stream {
    unsigned char *cursor;
    int read_count;
    int write_count;
    short flags;
    short number;
    unsigned char *buffer;
    int buffer_size;
    int line_buffer_size;
    void *cookie;
    FileRead read;
    FileWrite write;
    FileSeek seek;
    FileClose close;
    unsigned char extra[0x54 - 0x30];
    struct _reent *owner;
} Stream;

extern int __sread(struct _reent *owner, void *cookie, char *dest, int size);
extern int __swrite(struct _reent *owner, void *cookie, const char *src, int size);
extern int __sseek(struct _reent *owner, void *cookie, int offset, int mode);
extern int __sclose(struct _reent *owner, void *cookie);

void std_01ECF398(Stream *stream, int flags, int file, struct _reent *owner) {
    stream->owner = owner;
    stream->flags = flags;
    stream->number = file;
    stream->read = __sread;
    stream->write = __swrite;
    stream->seek = __sseek;
    stream->close = __sclose;
    stream->read_count = 0;
    stream->write_count = 0;
    stream->buffer = 0;
    stream->line_buffer_size = 0;
    stream->cookie = stream;
    stream->cursor = 0;
}

/* SCUS_976.15 boot 0x01EB15C0. Names the embedded request, source offset and destination
 * separately. This reaches the full extent with a different entry schedule.
 * Isolated SN link under pinned, as=pinned, -O2 -G0: 244 linked bytes,
 * 53 differing words, first at +0x0.
 * Compare the argument lifetimes with the original branch joins.
 */
struct Stream;

struct IopRequest {
    int state;
    int result;
    unsigned int file_offset;
    int size;
    void *destination;
    struct Stream *owner;
    unsigned int unknown18;
    void (*complete)(struct IopRequest *);
    struct IopRequest *prev;
    struct IopRequest *next;
};

struct Stream {
    unsigned char unknown00[32];
    int failed;
    int pending;
    unsigned int unknown28;
    unsigned int event_counters;
    unsigned char unknown30[24];
    unsigned int position;
    unsigned int fallback_position;
    unsigned int unknown50;
    unsigned int file_start;
    unsigned char unknown58[8];
    unsigned int buffer_available;
    unsigned char unknown64[8];
    void *write_cursor;
    unsigned int received_bytes;
    unsigned int end_offset;
    unsigned char unknown78[8];
    unsigned int read_counters;
    unsigned int read_started;
    struct IopRequest request;
};

extern int RAD_IOPGetIOStatus(void);
extern unsigned int RADTimerRead(void);
extern int RAD_IOPQueueAsyncReadAtTop(struct IopRequest *request);
extern void func_01EB0DB0(struct IopRequest *request);

void func_01EB15C0(struct Stream *stream)
{
    int read_size;

    if (RAD_IOPGetIOStatus() != 0) {
        stream->failed = 1;
        return;
    }
    if (stream->pending != 0)
        return;

    read_size = stream->end_offset - (stream->file_start + stream->received_bytes);
    if (stream->buffer_available >= 4096 && read_size > 0) {
        unsigned int time, offset;
        void *destination;
        struct IopRequest *request = &stream->request;

        stream->read_counters = stream->event_counters;
        time = RADTimerRead();
        stream->pending = 1;
        if (read_size > 4096)
            read_size = 4096;

        offset = stream->received_bytes;
        offset += stream->file_start;
        destination = stream->write_cursor;
        request->size = read_size;
        request->owner = stream;
        stream->read_started = time;
        request->file_offset = offset;
        request->destination = destination;
        request->complete = func_01EB0DB0;
        if (RAD_IOPQueueAsyncReadAtTop(request) == 0) {
            stream->failed = 1;
            stream->pending = 0;
        }
    } else {
        stream->position = stream->fallback_position;
    }
}

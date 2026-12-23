/* RAC5 role
 * Symbol: func_01EB17B8
 * Name: ReadHeader
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Reads the header part of a Bink movie and waits for it. Moves
 *   the file position to the given offset unless it is -1, reads the bytes
 *   into the destination, marks the reader as failed when fewer bytes arrive,
 *   advances the positions and limits the capacity to the rest of the file or
 *   the ring size. Returns the number of bytes read.
 * Evidence: BinkFileOpen installs it in the first slot of the file reader,
 *   and BinkOpen reads the movie header through it. The request result is used
 *   only when its state is 5.
 * Scope: SCUS_976.15, BOOT 0x01EB17B8, one placement
 */

/* USA boot 0x01EB17B8, 248 bytes. The completion handler func_01EB0DB0 runs
 * at interrupt time and updates the state and the counters of this record while
 * the player reads them, so these fields are volatile.
 */
typedef struct BinkIo BinkIo;
typedef struct ReadRequest ReadRequest;

struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    void *destination;
    BinkIo *reader;
    int file;
    void (*complete)(ReadRequest *request);
    ReadRequest *volatile previous;
    ReadRequest *volatile next;
};

struct BinkIo {
    unsigned char callbacks[0x20];
    volatile unsigned int failed;
    volatile unsigned int reading;
    volatile unsigned int bytes_read;
    volatile unsigned int working;
    volatile unsigned int total_time;
    volatile unsigned int foreground_time;
    volatile unsigned int idle_time;
    volatile unsigned int working_time;
    volatile unsigned int buffer_size;
    volatile unsigned int peak;
    volatile unsigned int capacity;
    volatile unsigned int available;
    volatile unsigned int suspended;
    volatile unsigned int file_position;
    unsigned int position;
    unsigned char *read_at;
    volatile unsigned int space;
    unsigned char *start;
    unsigned char *end;
    unsigned char *fill_at;
    unsigned int file_start;
    unsigned int file_size;
    unsigned int simulated_rate;
    int delay;
    unsigned int read_while_working;
    unsigned int read_started;
    ReadRequest request;
    unsigned char fieldsB0[0x94];
};

extern int RAD_IOPQueueAsyncReadAtTop(ReadRequest *request);

static __inline__ unsigned int ReadNow(BinkIo *io, int offset, void *destination, unsigned int size)
{
    ReadRequest *request = &io->request;

    request->offset = offset;
    request->size = size;
    request->destination = destination;
    request->complete = 0;
    if (RAD_IOPQueueAsyncReadAtTop(request)) {
        while (request->state < 3)
            ;
        if (request->state == 5)
            return request->result;
    }
    return 0;
}

int func_01EB17B8(BinkIo *io, int offset, void *destination, unsigned int size)
{
    unsigned int bytes;

    if (offset != -1 && io->file_position != offset)
        io->file_position = offset;
    bytes = ReadNow(io, io->file_position + io->file_start, destination, size);
    if (bytes != size)
        io->failed = 1;
    io->file_position += bytes;
    io->position = io->file_position;
    io->capacity = io->file_size - io->position < io->buffer_size ? io->file_size - io->position : io->buffer_size;
    return bytes;
}

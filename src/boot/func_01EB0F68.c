/* RAC5 role
 * Symbol: func_01EB0F68
 * Name: ControlReader
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Suspends or resumes the background reading of a Bink movie.
 *   Control bit 0 suspends it and bit 1 resumes it. With bit 31 set it also
 *   waits until the active read is finished, or starts the next read. Returns
 *   the suspend state.
 * Evidence: BinkFileOpen installs it in the slot at offset 0x18 of the file
 *   reader. The word at offset 0x50 is tested by the completion handler
 *   func_01EB0DB0 before it starts another read.
 * Scope: SCUS_976.15, BOOT 0x01EB0F68, one placement
 */

/* USA boot 0x01EB0F68, 384 bytes. The completion handler func_01EB0DB0 runs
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

extern int RAD_IOPGetIOStatus(void);
extern int RAD_IOPQueueAsyncReadAtTop(ReadRequest *request);
extern unsigned int RADTimerRead(void);
extern void func_01EB0DB0(ReadRequest *request);

static __inline__ void StartRead(BinkIo *io)
{
    int size;

    if (RAD_IOPGetIOStatus()) {
        io->failed = 1;
        return;
    }
    if (io->reading)
        return;
    size = io->file_size - (io->file_position + io->file_start);
    if (io->space >= 4096 && size > 0) {
        io->read_while_working = io->working;
        io->read_started = RADTimerRead();
        io->reading = 1;
        if (size > 4096)
            size = 4096;
        io->request.offset = io->file_position + io->file_start;
        io->request.size = size;
        io->request.destination = io->fill_at;
        io->request.reader = io;
        io->request.complete = func_01EB0DB0;
        if (!RAD_IOPQueueAsyncReadAtTop(&io->request)) {
            io->failed = 1;
            io->reading = 0;
        }
    } else {
        io->capacity = io->available;
    }
}

static __inline__ int Idle(BinkIo *io)
{
    if (io->failed)
        return 0;
    if (RAD_IOPGetIOStatus())
        io->failed = 1;
    else
        StartRead(io);
    return io->reading;
}

int func_01EB0F68(BinkIo *io, unsigned int control)
{
    if (control & 1) {
        if (io->suspended == 0)
            io->suspended = 1;
        if (control & 0x80000000) {
            do
                ;                           /* the completion handler clears it */
            while (io->reading);
        }
    } else if (control & 2) {
        if (io->suspended == 1)
            io->suspended = 0;
        if (control & 0x80000000)
            Idle(io);
    }
    return io->suspended;
}

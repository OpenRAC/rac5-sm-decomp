/* RAC5 role
 * Symbol: func_01EB19D8
 * Name: SetReaderBuffer
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Gives the file reader its ring buffer, the size of the file and
 *   an optional simulated data rate. Rounds the buffer size down to 4096-byte
 *   blocks, sets both ring positions to the start and marks the ring as empty.
 *   Interrupts are disabled while the fields change.
 * Evidence: BinkFileOpen installs it in the fourth slot of the file reader.
 *   DIntr and EIntr bracket the stores. The last value is the divisor of the
 *   delay computed after each read.
 * Scope: SCUS_976.15, BOOT 0x01EB19D8, one placement
 */

/* USA boot 0x01EB19D8, 148 bytes. The completion handler func_01EB0DB0 runs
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

extern int DIntr(void);
extern int EIntr(void);

void func_01EB19D8(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate)
{
    int enabled = DIntr();

    size = size / 4096 * 4096;
    io->space = size;
    io->buffer_size = size;
    io->file_size = file_size;
    io->end = (unsigned char *)buffer + size;
    io->read_at = buffer;
    io->fill_at = buffer;
    io->start = buffer;
    io->available = 0;
    io->simulated_rate = simulate;
    if (enabled)
        EIntr();
}

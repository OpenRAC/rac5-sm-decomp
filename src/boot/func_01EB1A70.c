/* RAC5 role
 * Symbol: func_01EB1A70
 * Name: CloseReader
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Closes the file of a Bink file reader. Removes the completion
 *   callback, cancels the reads that are still queued for the file and closes
 *   it.
 * Evidence: BinkFileOpen installs it in the close slot of the file reader.
 *   RAD_IOPCancelFileAsyncs and RAD_IOPCloseFile receive the file number of
 *   the reader.
 * Scope: SCUS_976.15, BOOT 0x01EB1A70, one placement
 */

/* USA boot 0x01EB1A70, 60 bytes. The completion handler func_01EB0DB0 runs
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

extern int RAD_IOPCancelFileAsyncs(int file);
extern int RAD_IOPCloseFile(int file);

void func_01EB1A70(BinkIo *io)
{
    io->request.complete = 0;
    RAD_IOPCancelFileAsyncs(io->request.file);
    io->reading = 0;
    RAD_IOPCloseFile(io->request.file);
}

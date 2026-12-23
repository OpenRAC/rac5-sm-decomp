/* RAC5 role
 * Symbol: BinkFileOpen
 * Name: BinkFileOpen
 * Kind: recovered
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Clears the file reader of a Bink movie and opens its file
 *   through the I/O processor, waiting until the request has finished. With
 *   flag 0x800000 the second argument is an already open file and is stored as
 *   it is. It then installs the reader callbacks and returns 1, or returns 0
 *   when the request could not be queued or failed.
 * Evidence: The boot symbol table names this address.
 *   RAD_IOPQueueAsyncOpenFile takes the request with the file name at offset
 *   0x0C, and state 5 is the only one whose result is used as the file. The
 *   callback at offset 0x10 is the one that BinkWait calls while it is idle.
 * Scope: SCUS_976.15, BOOT 0x01EB16B8, one placement
 */

/* USA boot 0x01EB16B8, 256 bytes. The reply handler of the I/O processor
 * link writes state, result and the third word of the request at interrupt
 * time, so these fields are volatile.
 */
struct iop_open_request {
    volatile int state;
    volatile int result;
    volatile int field_08;
    const char *name;
    int unknown10;
    void (*complete)(struct iop_open_request *request);
    struct iop_open_request *volatile prev;
    struct iop_open_request *volatile next;
};

typedef struct BinkIo BinkIo;

struct BinkIo {
    int (*read_header)(BinkIo *io, int offset, void *destination, unsigned int size);
    int (*read_frame)(BinkIo *io, unsigned int frame, int offset, void *destination, unsigned int size);
    unsigned int (*buffer_size)(BinkIo *io, unsigned int size);
    void (*set_info)(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate);
    int (*idle)(BinkIo *io);
    void (*close)(BinkIo *io);
    int (*background)(BinkIo *io, unsigned int control);
    unsigned char state[0x80];
    BinkIo *request_owner;
    int file;
    unsigned char unknowna4[0xa0];
};

extern void radmemset(void *target, int value, unsigned int bytes);
extern int RAD_IOPQueueAsyncOpenFile(struct iop_open_request *request);
extern int func_01EB17B8(BinkIo *io, int offset, void *destination, unsigned int size);
extern int func_01EB10E8(BinkIo *io, unsigned int frame, int offset, void *destination, unsigned int size);
extern unsigned int func_01EB19C8(BinkIo *io, unsigned int size);
extern void func_01EB19D8(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate);
extern int func_01EB18B0(BinkIo *io);
extern void func_01EB1A70(BinkIo *io);
extern int func_01EB0F68(BinkIo *io, unsigned int control);

int BinkFileOpen(BinkIo *io, const char *name, unsigned int flags)
{
    struct iop_open_request request;

    radmemset(io, 0, sizeof(*io));
    if (flags & 0x800000) {
        io->file = (int)name;
    } else {
        request.name = name;
        request.complete = 0;
        if (RAD_IOPQueueAsyncOpenFile(&request) == 0)
            return 0;
        while (request.state < 3)
            ;
        if (request.state != 5)
            return 0;
        io->file = request.result;
    }
    io->read_header = func_01EB17B8;
    io->read_frame = func_01EB10E8;
    io->buffer_size = func_01EB19C8;
    io->set_info = func_01EB19D8;
    io->idle = func_01EB18B0;
    io->close = func_01EB1A70;
    io->request_owner = io;
    io->background = func_01EB0F68;
    return 1;
}

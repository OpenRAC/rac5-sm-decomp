/* RAC5 role
 * Symbol: func_01ED4F40
 * Name: HandleFileReply
 * Kind: descriptive
 * Subsystem: File I/O / File server
 * Confidence: high
 * Behavior: Command handler for the end of a file operation. Copies the
 *   result from the uncached reply buffer to the caller unless the request
 *   number is negative, then does the work of some commands: the unaligned
 *   ends of a read, a directory entry, a file status or up to 1024 bytes of
 *   control data. A negative request number clears its entry in _sceFs_q, any
 *   other one is a semaphore that is signalled.
 * Evidence: sceFsInit installs this body for command 0x80000011 and passes
 *   the two buffers D_01FE65C0 to the server. sceLseek and the other calls
 *   wait for the semaphore or leave a negative number in _sceFs_q. The names
 *   of the commands follow from the copied sizes and are descriptive.
 * Scope: SCUS_976.15, BOOT 0x01ED4F40, one placement
 */

/* USA boot 0x01ED4F40, 948 bytes. _sceFs_q is volatile here as in
 * sceLseek.c: this interrupt handler clears the entries that sceLseek, sceRead
 * and sceWrite fill.
 */
typedef struct {
    unsigned int header[3];
    int buffer;                     /* 0x0C */
} FsReplyPacket;

typedef struct {
    int head_size;
    int tail_size;                  /* 0x04 */
    unsigned char *head;            /* 0x08 */
    unsigned char *tail;            /* 0x0C */
    unsigned char head_bytes[0x40]; /* 0x10 */
    unsigned char tail_bytes[0x40]; /* 0x50 */
} FsReadEnds;

extern int D_01EFEFE0;
extern int D_01EFEFD8;
extern unsigned char D_01FE65C0[2][0x440];
extern volatile int _sceFs_q[32];
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int iSignalSema(int semaphore);

void func_01ED4F40(FsReplyPacket *packet, void *argument)
{
    int request;
    int command;
    void *result;
    int result_size;
    void *destination;
    unsigned int size;
    unsigned char *reply;
    unsigned char *cached;
    unsigned char *uncached;
    FsReadEnds *ends;
    int i;

    D_01EFEFD8 = D_01EFEFE0 != 0 ? packet->buffer : 0;
    reply = (unsigned char *)((unsigned int)D_01FE65C0[D_01EFEFD8] | 0x20000000);
    memcpy(&request, reply, 4);
    memcpy(&command, reply + 4, 4);
    memcpy(&result, reply + 8, 4);
    memcpy(&result_size, reply + 12, 4);
    if (request >= 0)
        memcpy(result, reply + 0x10, result_size);
    switch (command) {
    case 2:
        /* The ends of a read that do not fill a cache line. */
        ends = (FsReadEnds *)(reply + 0x14);
        if (ends->head_size > 0) {
            cached = ends->head;
            uncached = (unsigned char *)((unsigned int)cached | 0x20000000);
            for (i = 0; i < ends->head_size; i++)
                cached[i] = uncached[i] = ends->head_bytes[i];
        }
        if (ends->tail_size > 0) {
            cached = ends->tail;
            uncached = (unsigned char *)((unsigned int)cached | 0x20000000);
            for (i = 0; i < ends->tail_size; i++)
                cached[i] = uncached[i] = ends->tail_bytes[i];
        }
        break;
    case 11:
        if (*(int *)result > 0) {
            memcpy(&destination, reply + 0x14, 4);
            memcpy(destination, reply + 0x18, 0x144);
        }
        break;
    case 12:
        memcpy(&destination, reply + 0x14, 4);
        memcpy(destination, reply + 0x18, 0x40);
        break;
    case 23:
    case 25:
    case 26:
        memcpy(&destination, reply + 0x14, 4);
        memcpy(&size, reply + 0x18, 4);
        if (size > 0x400)
            size = 0x400;
        memcpy(destination, reply + 0x1C, size);
        break;
    }
    if (request < 0) {
        request = -request;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == request) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(request);
    }
}

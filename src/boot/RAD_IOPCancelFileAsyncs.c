/* RAC5 role
 * Symbol: RAD_IOPCancelFileAsyncs
 * Name: RAD_IOPCancelFileAsyncs
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Requests
 * Confidence: high
 * Behavior: Cancels all asynchronous reads of one file. With interrupts
 *   disabled it unlinks every queued request whose file field matches, marks
 *   it with state 3 and collects those that have a completion callback, and it
 *   also marks the active request when it belongs to the file. Then it calls
 *   the collected callbacks unless they are disabled, waits until the active
 *   request is finished and returns the number of canceled requests. Returns 0
 *   when the link is not running.
 * Evidence: The boot symbol table names this address. D_01FD3D78 and
 *   D_01FD3DA0 are the two ends of the request queue used by
 *   RAD_IOPQueueAsyncReadAtTop, D_01EFC160 is the running flag and D_01FD3E4C
 *   holds the active request. That D_01EFC164 disables the callbacks is read
 *   from this test only.
 * Scope: SCUS_976.15, BOOT 0x01EAEF80, one placement
 */

/* USA boot 0x01EAEF80, 380 bytes. The reply handler at 0x01EAE848, which
 * RAD_IOPStartUp registers, runs at interrupt time. It changes the state and
 * the result of the active request, clears D_01FD3E4C and starts the next
 * request, which unlinks it from the queue. These fields are volatile for that
 * reason.
 */
struct iop_req {
    volatile int state;                 /* 0x00 */
    volatile int result;                /* 0x04 */
    int pad_8[4];
    int file;                           /* 0x18 */
    void (*complete)(struct iop_req *); /* 0x1C */
    struct iop_req * volatile prev;     /* 0x20 */
    struct iop_req * volatile next;     /* 0x24 */
};

extern int D_01EFC160;
extern int D_01EFC164;
extern struct iop_req D_01FD3D78;
extern struct iop_req D_01FD3DA0;
extern struct iop_req * volatile D_01FD3E4C;
extern int DIntr(void);
extern int EIntr(void);

int RAD_IOPCancelFileAsyncs(int file)
{
    struct iop_req *req;
    int count = 0;
    struct iop_req *canceled = 0;
    struct iop_req *next;
    int old;

    if (D_01EFC160 == 0)
        return 0;
    old = DIntr();
    for (req = D_01FD3DA0.prev; req != &D_01FD3D78; req = req->prev) {
        if (req->file == file) {
            void (*complete)(struct iop_req *) = req->complete;

            req->prev->next = req->next;
            req->next->prev = req->prev;
            req->state = 3;
            if (complete) {
                req->next = canceled;
                canceled = req;
            }
            count++;
        }
    }
    req = 0;
    if (D_01FD3E4C && D_01FD3E4C->file == file) {
        req = D_01FD3E4C;
        req->state = 3;
        count++;
    }
    if (old)
        EIntr();
    next = canceled;
    while (next) {
        struct iop_req *done = next;
        void (*complete)(struct iop_req *);

        next = next->next;
        complete = done->complete;
        if (complete && !D_01EFC164)
            complete(done);
    }
    if (req) {
        while (req == D_01FD3E4C)
            ;
    }
    return count;
}

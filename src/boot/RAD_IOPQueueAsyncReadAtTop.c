/* RAC5 role
 * Symbol: RAD_IOPQueueAsyncReadAtTop
 * Name: RAD_IOPQueueAsyncReadAtTop
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Requests
 * Confidence: high
 * Behavior: Marks a read request as pending and inserts it at the head of the
 *   read queue with interrupts disabled. Wakes the queue unless a request is
 *   active. Returns 0 when the link is not running and 1 otherwise.
 * Evidence: The boot symbol table names this address. D_01FD3D78 heads the
 *   queue and D_01EFC160 is the running flag. func_01EAE198 starts the next
 *   request.
 * Scope: SCUS_976.15, BOOT 0x01EAF658, one placement
 */

/* USA boot 0x01EAF658, 148 bytes. The request fields are volatile because the
 * reply handler, which runs at interrupt time, updates the state and unlinks
 * requests.
 */
struct iop_req {
    volatile int state;                    /* 0x00 */
    volatile int result;                   /* 0x04 */
    int pad_8[6];
    struct iop_req * volatile prev; /* 0x20 */
    struct iop_req * volatile next;         /* 0x24 */
};

extern int D_01EFC160;
extern int D_01EFC1C8;
extern struct iop_req D_01FD3D78;
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EAE198(void);

int RAD_IOPQueueAsyncReadAtTop(struct iop_req *req)
{
    int old;

    if (D_01EFC160 == 0)
        return 0;
    old = DIntr();
    req->state = 1;
    req->result = 0;
    req->next = D_01FD3D78.next;
    D_01FD3D78.next = req;
    req->next->prev = req;
    req->prev = &D_01FD3D78;
    if (old)
        EIntr();
    if (D_01EFC1C8 == 0)
        func_01EAE198();
    return 1;
}

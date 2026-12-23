/* RAC5 role
 * Symbol: RAD_IOPQueueAsyncOpenFile
 * Name: RAD_IOPQueueAsyncOpenFile
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Requests
 * Confidence: high
 * Behavior: Marks an open-file request as pending with a result of -1 and
 *   appends it to the end of the file request queue with interrupts disabled,
 *   then wakes the queue. Returns 0 when the link is not running and 1
 *   otherwise.
 * Evidence: The boot symbol table names this address. D_01FD3D58 is the end
 *   record of the queue and D_01EFC160 is the running flag, as in
 *   RAD_IOPQueueAsyncReadAtTop; func_01EAE198 starts the next request. What
 *   the third field of the request holds is not shown by this code.
 * Scope: SCUS_976.15, BOOT 0x01EAF5C8, one placement
 */

/* USA boot 0x01EAF5C8, 140 bytes. The reply handler at 0x01EAE848, which
 * RAD_IOPStartUp registers, runs at interrupt time. It ends the active request
 * and starts the next one, which changes the state and the links of the queued
 * requests. These fields are volatile for that reason.
 */
struct iop_req {
    volatile int state;                /* 0x00 */
    int result;                        /* 0x04 */
    int field_08;                      /* 0x08 */
    int pad_c[3];
    struct iop_req * volatile prev;    /* 0x18 */
    struct iop_req * volatile next;    /* 0x1C */
};

extern int D_01EFC160;
extern struct iop_req D_01FD3D58;
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EAE198(void);

int RAD_IOPQueueAsyncOpenFile(struct iop_req *req)
{
    int old;

    if (D_01EFC160 == 0)
        return 0;
    old = DIntr();
    req->state = 1;
    req->result = -1;
    req->field_08 = 0;
    req->prev = D_01FD3D58.prev;
    D_01FD3D58.prev = req;
    req->prev->next = req;
    req->next = &D_01FD3D58;
    if (old)
        EIntr();
    func_01EAE198();
    return 1;
}

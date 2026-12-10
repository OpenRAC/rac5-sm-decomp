/* RAD_IOPQueueAsyncReadAtTop 0x01EAF658, 148 body bytes: if the IOP queue
 * is ready, mark the request pending and push it at the head of the read
 * queue with interrupts disabled, then wake the queue thread unless it is
 * already busy. The request fields are shared with interrupt-time code and
 * declared volatile: retail keeps their stores in source order and reads the
 * link field again after storing it. Measured 10 December 2026: all 148 body
 * bytes are exact after an isolated SN link under pinned -O2 -G0 with the
 * GNU assembler. Rebuilt tools; unaccepted witness.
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
extern void iop_wake_01EAE198(void);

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
        iop_wake_01EAE198();
    return 1;
}

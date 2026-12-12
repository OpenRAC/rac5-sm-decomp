/* USA RAD_IOPQueueAsyncOpenFile, 0x01EAF5C8, 140 body bytes.
 * The SIF handler at 0x01EAE848 registered by RAD_IOPStartUp writes the
 * first three fields through the active request at 0x01FD3E48. It also
 * calls func_01EAE198, which removes requests from the head and updates
 * the predecessor link of the following request (possibly the tail).
 * Startup links the head at 0x01FD3D38 to the tail at 0x01FD3D58.
 * Enqueue reads the old tail link before publishing the initial result.
 *
 * 12 December 2026, pinned -O2 -G0, GNU as and isolated SN link:
 * 5 differing words, down from 18. First difference at +0x3C.
 * Retry when the scheduler can account for the order and allocation
 * of the initial result and the old tail link. No matching credit.
 */
struct iop_req {
    volatile int state;                    /* 0x00 */
    volatile int result;                   /* 0x04 */
    volatile int field_08;                 /* 0x08 */
    int pad_c[3];
    struct iop_req * volatile prev;        /* 0x18 */
    struct iop_req * volatile next;        /* 0x1C */
};

extern int D_01EFC160;
extern struct iop_req D_01FD3D58;
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EAE198(void);

int RAD_IOPQueueAsyncOpenFile(struct iop_req *req)
{
    int old;
    struct iop_req *last;

    if (D_01EFC160 == 0)
        return 0;
    old = DIntr();
    req->state = 1;
    req->field_08 = 0;
    last = D_01FD3D58.prev;
    req->result = -1;
    req->prev = last;
    D_01FD3D58.prev = req;
    req->prev->next = req;
    req->next = &D_01FD3D58;
    if (old)
        EIntr();
    func_01EAE198();
    return 1;
}

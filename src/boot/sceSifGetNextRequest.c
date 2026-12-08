/* sceSifGetNextRequest 0x01ED4A80 -- pops the next pending request from a data queue with interrupts disabled and updates the queue's active flag. */
#include "sif_rpc_layout.h" /* sha256: 73c843a17cd4c6211ffa4ae5ace359a25368db2fffc309c6f61839ad8057422e */

extern int DIntr(void);
extern int EIntr(void);

SifServer *sceSifGetNextRequest(SifQueue *qd) {
    SifServer *r;

    DIntr();
    r = qd->pending_head;
    if (r == 0) {
        qd->request_active = 0;
    } else {
        qd->request_active = 1;
        qd->pending_head = r->next_request;
    }
    EIntr();
    return r;
}

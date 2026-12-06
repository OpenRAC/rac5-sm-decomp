/* sceSifRemoveRpcQueue 0x01ED49F0 -- unlinks a data queue from the global queue list with interrupts disabled; returns the predecessor (or the list head). */
#include "sif_rpc_layout.h" /* sha256: 73c843a17cd4c6211ffa4ae5ace359a25368db2fffc309c6f61839ad8057422e */

extern SifRpcData D_01FE58C0;
extern int DIntr(void);
extern int EIntr(void);

SifQueue *sceSifRemoveRpcQueue(SifQueue *qd) {
    SifQueue *s;

    DIntr();
    s = D_01FE58C0.queue_head;
    if (s == qd) {
        D_01FE58C0.queue_head = s->link;
    } else {
        while (s != 0) {
            if (s->link == qd) {
                s->link = qd->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}

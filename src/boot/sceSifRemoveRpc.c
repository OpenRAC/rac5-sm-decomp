/* sceSifRemoveRpc 0x01ED4958 -- unlinks a server record from a queue's singly linked list with interrupts disabled; returns the predecessor (or the queue head). */
#include "sif_rpc_layout.h" /* sha256: 73c843a17cd4c6211ffa4ae5ace359a25368db2fffc309c6f61839ad8057422e */

extern int DIntr(void);
extern int EIntr(void);

SifServer *sceSifRemoveRpc(SifServer *sd, SifQueue *qd) {
    SifServer *s;

    DIntr();
    s = qd->head;
    if (s == sd) {
        qd->head = s->link;
    } else {
        while (s != 0) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}

/* RAC5 role
 * Symbol: Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb
 * Name: Spiral_EmitJoint
 * Kind: recovered
 * Subsystem: Particles / Spirals
 * Confidence: high
 * Behavior: Appends one joint to a spiral group. When a restart is requested
 *   and the group already has joints, first repeats the last joint and adds a
 *   second one at the new parameter. Stops early when no particle is
 *   available.
 * Evidence: The boot symbol table names this address. PAR_Emit__FPiP9PAR_Groupi
 *   supplies each particle and reports success. The previous joint is found
 *   from the two counters of the current node.
 * Scope: SCUS_976.15, BOOT 0x01E754C8, one placement
 */

/* USA boot 0x01E754C8, 260 bytes. Adapted from the accepted level copies of
 * this function. A particle is 0x14 bytes long.
 */
typedef struct {
    float x;
    float y;
    char pad8[0xC];
} Pt;
typedef struct {
    float x;
    float y;
} P2;
typedef struct {
    char pad0[8];
    Pt *pts;
    unsigned short a;
    unsigned short b;
} Hdr;
typedef struct Node {
    Hdr *h;
    struct Node *next;
} Node;
extern void *PAR_Emit__FPiP9PAR_Groupi(int *ok, Node *n, int k);

void Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb(Node *n, const float *val, int flag)
{
    int ok0, ok1, ok2;
    P2 *v;
    P2 *v1;
    P2 *v2;
    Pt *e;
    float x, y;
    int cnt;

    if (flag != 0 && n->next != n) {
        cnt = n->h->a + n->h->b - 1;
        e = (Pt *)((char *)n->h->pts + cnt * 0x14);
        x = e->x;
        y = e->y;
        v = PAR_Emit__FPiP9PAR_Groupi(&ok0, n, 1);
        if (ok0 == 0)
            return;
        v->x = x;
        v->y = y;
        v1 = PAR_Emit__FPiP9PAR_Groupi(&ok1, n, 1);
        if (ok1 == 0)
            return;
        v1->y = *val;
        v1->x = 1.0f;
    }
    v2 = PAR_Emit__FPiP9PAR_Groupi(&ok2, n, 1);
    if (ok2 != 0) {
        v2->x = 1.0f;
        v2->y = *val;
    }
}

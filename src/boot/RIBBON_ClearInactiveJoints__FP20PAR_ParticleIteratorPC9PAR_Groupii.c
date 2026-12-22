/* RAC5 role
 * Symbol: RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii
 * Name: RIBBON_ClearInactiveJoints
 * Kind: recovered
 * Subsystem: Particles / Ribbons
 * Confidence: high
 * Behavior: Drops the joints of a ribbon that come before its first active one.
 *   Empties every node before that joint, moves the start of its own node to
 *   it and returns 1. Empties all nodes and returns 0 when no joint is active.
 * Evidence: The boot symbol table names this address. func_1E75280 finds the
 *   joint and stores its node and position in the iterator.
 * Scope: SCUS_976.15, BOOT 0x01E75308, one placement
 */

/* USA boot 0x01E75308, 240 bytes. The iterator node is read once before the
 * loop.
 */
typedef struct PAR_Node {
    struct PAR_Node *prev;
    struct PAR_Node *next;
    int base;
    unsigned short first;
    unsigned short last;
} PAR_Node;
typedef struct PAR_Group {
    int w00;
    PAR_Node *list;
    struct PAR_Group *next;
    struct PAR_Group *prev;
} PAR_Group;
typedef struct PAR_ParticleIterator {
    PAR_Node *node;
    int pos;
} PAR_ParticleIterator;
extern int func_1E75280(PAR_ParticleIterator *, PAR_Node *, PAR_Node *, int, int);

int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it, const PAR_Group *g, int stride, int off) {
    PAR_Node *head = g->list;
    PAR_Node *n;
    PAR_Node *m, *end;
    int v;
    if (func_1E75280(it, head, head->prev, stride, off)) {
        end = it->node;
        for (n = head; n != end; n = n->next)
            n->last = 0;
        v = (it->pos - n->base) / stride;
        n->last -= v - n->first;
        n->first = v;
        return 1;
    }
    for (m = g->list; m != (PAR_Node *)g; m = m->next)
        m->last = 0;
    return 0;
}

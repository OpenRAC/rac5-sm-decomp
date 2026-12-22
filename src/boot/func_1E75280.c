/* RAC5 role
 * Symbol: func_1E75280
 * Name: FindFirstActiveJoint
 * Kind: descriptive
 * Subsystem: Particles / Ribbons
 * Confidence: high
 * Behavior: Scans the samples of a chain of particle nodes for the first one
 *   whose value at the given offset is positive. Stores the node and position
 *   just before it in the iterator and returns 1; a hit on the very first
 *   sample stores that sample. Returns 0 and leaves the iterator alone when
 *   nothing is positive.
 * Evidence: RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii
 *   calls this body and uses the stored position as the new start of the
 *   ribbon.
 * Scope: SCUS_976.15, BOOT 0x01E75280, one placement
 */

/* USA boot 0x01E75280, 136 bytes. The types follow that caller. The field
 * called last counts samples from first.
 */
typedef struct PAR_Node {
    struct PAR_Node *prev;
    struct PAR_Node *next;
    int base;
    unsigned short first;
    unsigned short last;
} PAR_Node;
typedef struct PAR_ParticleIterator {
    PAR_Node *node;
    int pos;
} PAR_ParticleIterator;

int func_1E75280(PAR_ParticleIterator *it, PAR_Node *previous_node, PAR_Node *end,
                 int stride, int off)
{
    PAR_Node *node = previous_node;
    int previous = node->base + node->first * stride;

    do {
        int pos = node->base + node->first * stride;
        int limit = pos + node->last * stride;
        do {
            if (*(float *)(pos + off) > 0.0f) {
                it->node = previous_node;
                it->pos = previous;
                return 1;
            }
            previous = pos;
            pos += stride;
            previous_node = node;
        } while (pos != limit);
        node = node->next;
    } while (node != end);
    return 0;
}

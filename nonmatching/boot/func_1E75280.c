/* USA SCUS_976.15 boot, 0x01E75280. Types and symbol follow the caller
 * RIBBON_ClearInactiveJoints. The second counter is a count from first.
 * Return the position preceding the first positive sample, carrying it
 * across nodes. A hit on the first sample returns that sample itself.
 * Both loops run at least once. Failure leaves the iterator untouched.
 * Isolated SN link with pinned -O2 -G0 and the GNU assembler reproduces
 * all 136 bytes. Provisional witness, no matching credit claimed.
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

/* RAC5 role
 * Symbol: func_01E7A3A0
 * Name: CompareParticleGroupKeys
 * Kind: descriptive
 * Subsystem: Particles / Draw order
 * Confidence: high
 * Behavior: Compares two pairs of a sort key and a group index for qsort.
 *   Returns -1 or 1 by the unsigned key, and the difference of the indices
 *   when the keys are equal, so that equal keys keep their order.
 * Evidence: func_1E7A3E0 builds the pairs and gives this function to qsort.
 * Scope: SCUS_976.15, BOOT 0x01E7A3A0, one placement
 */

/* USA boot 0x01E7A3A0, 60 bytes. */
struct ParGroupKey {
    unsigned int key;
    int index;
};

int func_01E7A3A0(const void *a, const void *b)
{
    const struct ParGroupKey *first = a;
    const struct ParGroupKey *second = b;

    if (first->key < second->key)
        return -1;
    if (first->key > second->key)
        return 1;
    return first->index - second->index;
}

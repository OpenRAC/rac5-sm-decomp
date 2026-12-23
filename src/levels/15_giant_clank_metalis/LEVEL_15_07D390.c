/* RAC5 role
 * Symbol: func_07D390
 * Name: CompareDrawEntries
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Comparison function for sorting a draw list. Entries are ordered
 *   by their key, then by a halfword and two bytes, and last by the number
 *   they got when they were added, so that equal entries keep their order.
 *   Returns a negative, zero or positive value.
 * Evidence: No direct call exists: LEVEL_01:0x099628 passes this function to
 *   qsort for the 20-byte entries of a draw layer. LEVEL_01:0x0994D8 writes
 *   the entry number at 0x08. The meaning of the halfword and of the two bytes
 *   is inferred, as that function only clears the first two.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07D390, LEVEL_21.REL + 0x07D390; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07D390 */
typedef struct {
    unsigned int key;
    unsigned short order_04;
    unsigned char order_06;
    unsigned char order_07;
    unsigned short index;
    char pad0A[10];
} Entry;

int func_07D390(const void *a, const void *b)
{
    const Entry *first = a;
    const Entry *second = b;
    int left;
    int right;

    if (first->key < second->key) {
        return -1;
    }
    if (first->key > second->key) {
        return 1;
    }
    left = first->order_04;
    right = second->order_04;
    if (left != right) {
        return left - right;
    }
    left = first->order_06;
    right = second->order_06;
    if (left != right) {
        return left - right;
    }
    left = first->order_07;
    right = second->order_07;
    if (left != right) {
        return left - right;
    }
    return first->index - second->index;
}

/* RAC5 role
 * Symbol: func_07D408
 * Name: CompareDrawRecords
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Compares two 20-byte draw records for a sort. The unsigned key
 *   decides first and gives -1 or 1; records with the same key are ordered by
 *   a 16-bit field, then by a byte, then by their 16-bit slot number. Returns
 *   a negative, zero or positive value.
 * Evidence: No direct call exists: LEVEL_01:0x099540 of the same module
 *   passes the address to qsort with a record size of 20 bytes and the table
 *   and count that LEVEL_01:0x0994D8 fills. LEVEL_01:0x0994D8 stores 0 in the
 *   two middle fields and the slot index in the last one; the use of the
 *   middle fields is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07D408, LEVEL_21.REL + 0x07D408; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07D408 */
typedef struct {
    unsigned int key;
    unsigned short order;
    unsigned char kind;
    char pad07;
    unsigned short slot;
} Entry;

int func_07D408(const Entry *a, const Entry *b)
{
    int left;
    int right;

    if (a->key < b->key) {
        return -1;
    }
    if (b->key < a->key) {
        return 1;
    }
    left = a->order;
    right = b->order;
    if (left != right) {
        return left - right;
    }
    left = a->kind;
    right = b->kind;
    if (left != right) {
        return left - right;
    }
    return a->slot - b->slot;
}

/* RAC5 role
 * Symbol: func_01E79040
 * Name: DRAW_ComparePreRender
 * Kind: descriptive
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Orders two queued pre-render calls for a sort: first by the
 *   32-bit key, then by depth, by kind and by the order in which they were
 *   queued. Returns a negative number, zero or a positive number.
 * Evidence: The function at boot 0x01E790B0, which runs the pre-render queue
 *   of a draw context, passes this address to qsort for the 20-byte records of
 *   the queue. The meaning of the byte at offset 6 is taken from the mesh
 *   records, which have the same layout.
 * Scope: SCUS_976.15, BOOT 0x01E79040, one placement
 */

/* USA boot 0x01E79040, 100 bytes. */
typedef struct {
    unsigned int key;
    unsigned short depth;
    unsigned char kind;
    unsigned char opaque_7;
    unsigned short index;
    unsigned char opaque_a[10];
} DrawPreRender;

int func_01E79040(const void *left, const void *right)
{
    const DrawPreRender *a = left;
    const DrawPreRender *b = right;
    int first;
    int second;

    if (a->key < b->key)
        return -1;
    if (a->key > b->key)
        return 1;
    first = a->depth;
    second = b->depth;
    if (first != second)
        return first - second;
    first = a->kind;
    second = b->kind;
    if (first != second)
        return first - second;
    return a->index - b->index;
}

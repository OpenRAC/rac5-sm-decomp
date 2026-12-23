/* RAC5 role
 * Symbol: func_01E78FC8
 * Name: DRAW_CompareMeshes
 * Kind: descriptive
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Orders two meshes of the draw list for a sort: first by the
 *   32-bit key, then by depth, kind, material flags and the order in which
 *   they were added. Returns a negative number, zero or a positive number.
 * Evidence: DRAW_PostUpdate__FUi passes this address to qsort for the
 *   20-byte mesh records. DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi
 *   fills the compared fields.
 * Scope: SCUS_976.15, BOOT 0x01E78FC8, one placement
 */

/* USA boot 0x01E78FC8, 120 bytes. */
typedef struct {
    unsigned int key;
    unsigned short depth;
    unsigned char kind;
    unsigned char material_flags;
    unsigned short index;
    unsigned char opaque_a[10];
} DrawMesh;

int func_01E78FC8(const void *left, const void *right)
{
    const DrawMesh *a = left;
    const DrawMesh *b = right;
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
    first = a->material_flags;
    second = b->material_flags;
    if (first != second)
        return first - second;
    return a->index - b->index;
}

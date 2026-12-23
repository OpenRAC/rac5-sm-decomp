/* RAC5 role
 * Symbol: func_133420
 * Name: GCSWORLD_FindNearestInCircle
 * Kind: descriptive
 * Subsystem: Giant Clank / World grid
 * Confidence: high
 * Behavior: Finds the grid entry nearest to a point, in the plane of the
 *   grid, whose flags masked with the first integer equal the second one. It
 *   tests the overflow list and then the cells within the range plus 6 units,
 *   on a grid of 16 by 8 cells of 12 units, and returns the nearest entry
 *   closer than the range, or null.
 * Evidence: D_002F3D68 holds the two axes of the grid plane, the cell table
 *   and the overflow list; the accepted function at 0x0F87B8 of the same
 *   module fills these cells. The same function in OpenRAC/rac-sac-decomp is
 *   named GCSWORLD_FindNearestInCircle. The meaning of the flag bits is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x133420, LEVEL_21.REL + 0x133420; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x133420 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GridEntry {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    int flags;                  /* 0x10 */
    void *object;               /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;         /* 0x0 */
    int count;                  /* 0x4 */
} GridCell;

typedef struct GridSpace {
    float rows[2][3];           /* 0x000 */
    char pad_018[0x110];
    GridCell *cells;            /* 0x128 */
    GridCell overflow;          /* 0x12C */
} GridSpace;

extern GridSpace D_002F3D68;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

GridEntry *func_133420(const VEC3 *point, float range, int mask, int value)
{
    float xx = D_002F3D68.rows[0][0];
    float xy = D_002F3D68.rows[0][1];
    float xz = D_002F3D68.rows[0][2];
    float yx = D_002F3D68.rows[1][0];
    float yy = D_002F3D68.rows[1][1];
    float yz = D_002F3D68.rows[1][2];
    float x = point->x * xx + point->y * xy + point->z * xz;
    float y = point->x * yx + point->y * yy + point->z * yz;
    float reach = range + 6.0f;
    int left = (int)((x - reach - -96.0f) * (1.0f / 12.0f));
    int top = (int)((y - reach - -48.0f) * (1.0f / 12.0f));
    int right = (int)((x + reach - -96.0f) * (1.0f / 12.0f));
    int bottom = (int)((y + reach - -48.0f) * (1.0f / 12.0f));
    int width;
    int height;
    GridCell *current;
    GridCell *rowEnd;
    GridCell *last;
    GridCell *cell;
    GridEntry *nearest;
    float best;
    int skip;
    int columns = 16;

    left = Max(left, 0);
    top = Max(top, 0);
    right = Min(right, 15);
    bottom = Min(bottom, 7);
    width = right - left + 1;
    height = bottom - top + 1;
    if ((height <= 0) | (width <= 0)) {
        height = 0;
        width = 0;
    }
    rowEnd = D_002F3D68.cells + (top * columns + left) + width - columns;
    skip = columns - width;
    last = rowEnd + height * columns;
    best = range * range;
    nearest = 0;
    cell = &D_002F3D68.overflow;
    current = rowEnd;
    for (;;) {
        GridEntry *entry = cell->entries;
        GridEntry *end = entry + cell->count;

        for (; entry != end; entry++) {
            if ((entry->flags & mask) == value) {
                float dx = (entry->center.x * xx + entry->center.y * xy + entry->center.z * xz) - x;
                float dy = (entry->center.x * yx + entry->center.y * yy + entry->center.z * yz) - y;
                float distance = dx * dx + dy * dy;

                if (distance < best) {
                    best = distance;
                    nearest = entry;
                }
            }
        }
        if (current == rowEnd) {
            if (current == last)
                break;
            rowEnd = current + 16;
            cell = current + skip;
            current = cell + 1;
        } else {
            cell = current;
            current++;
        }
    }
    return nearest;
}

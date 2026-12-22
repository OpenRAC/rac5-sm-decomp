/* RAC5 role
 * Symbol: func_1331E0
 * Name: CollectGridEntriesInRadius
 * Kind: descriptive
 * Subsystem: Collision / Arena grid
 * Confidence: high
 * Behavior: Projects a point on the two axes of the arena grid and computes
 *   the block of 12-unit cells touched by the radius plus 6, clamped to 16 by
 *   8 cells. Walks the list of large entries first and then every cell of the
 *   block, and appends to the shared output list each entry whose masked flags
 *   equal the given value and whose sphere overlaps the query sphere. Returns
 *   the number of entries written.
 * Evidence: The cell table, the extra list and the output buffer are fields
 *   of the record D_002F3D20; the overlap test compares the squared distance
 *   with the squared sum of the radii. What the entries represent is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1331E0, LEVEL_21.REL + 0x1331E0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1331E0 */
#define GRID_MIN_U (-96.0f)
#define GRID_MIN_V (-48.0f)
#define GRID_SCALE 0.083333336f

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, r;
    unsigned flags;
    int pad14;
} Entry;

typedef struct {
    Entry *base;
    int count;
} Cell;

typedef struct {
    char pad0[0x48];
    float axes[6];
    char pad60[0x170 - 0x60];
    Cell *grid;
    Cell large;
    Entry **out;
} Grid;

extern Grid D_002F3D20;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

int func_1331E0(Vec3 *point, unsigned mask, unsigned value, float radius)
{
    float *axes = D_002F3D20.axes;
    float px = point->x;
    float py = point->y;
    float pz = point->z;
    float u = px * axes[0] + py * axes[1] + pz * axes[2];
    float v = px * axes[3] + py * axes[4] + pz * axes[5];
    float reach = radius + 6.0f;
    int u0 = (int)((u - reach - GRID_MIN_U) * GRID_SCALE);
    int v0 = (int)((v - reach - GRID_MIN_V) * GRID_SCALE);
    int u1 = (int)((u + reach - GRID_MIN_U) * GRID_SCALE);
    int v1 = (int)((v + reach - GRID_MIN_V) * GRID_SCALE);
    int width;
    int height;
    int skip;
    Cell *cell;
    Cell *row;
    Cell *next;
    Cell *end;
    Entry **out;

    u0 = Max(u0, 0);
    v0 = Max(v0, 0);
    u1 = Min(u1, 15);
    v1 = Min(v1, 7);
    width = u1 - u0 + 1;
    height = v1 - v0 + 1;
    if ((height < 1) | (width < 1)) {
        height = 0;
        width = 0;
    }
    row = D_002F3D20.grid + (v0 * 16 + u0) + width - 16;
    skip = (16 - width) * sizeof(Cell);
    end = row + height * 16;
    out = D_002F3D20.out;
    cell = &D_002F3D20.large;
    next = row;
    for (;;) {
        Entry *entry = cell->base;
        Entry *last = entry + cell->count;

        for (; entry != last; entry++) {
            if ((entry->flags & mask) == value) {
                float dx = entry->x - px;
                float dy = entry->y - py;
                float dz = entry->z - pz;
                float limit = radius + entry->r;

                if (dx * dx + dy * dy + dz * dz < limit * limit)
                    *out++ = entry;
            }
        }
        if (next == row) {
            if (next == end)
                goto done;
            row = next + 16;
            cell = (Cell *)((char *)next + skip);
            next = cell + 1;
        } else {
            cell = next;
            next++;
        }
    }
done:
    return out - D_002F3D20.out;
}

/* LEVEL_15:0x133658. Collects filtered contacts that intersect the swept sphere. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
    int flags;
    void *object;
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Bucket;

typedef struct {
    char pad_00[0x48];
    Vec3 basis_x, basis_y;
    char pad_60[0x110];
    Bucket *grid;
    Bucket unpartitioned;
    Entry **results;
} ContactWorld;

extern ContactWorld D_002F3D20;
extern float fabsf(float);

static __inline__ float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_133658(const Vec3 *start, const Vec3 *direction, int mask, int filter,
                float length, float radius)
{
    Vec3 end, midpoint;
    float near_x, near_y, far_x, far_y;
    float center_x, center_y, extent_x, extent_y;
    float half_length;
    float margin;
    int x0, y0, x1, y1, columns, rows, column, row;
    const Bucket *bucket;
    const Bucket *grid;
    Entry **result;

    end.x = start->x + direction->x * length;
    end.y = start->y + direction->y * length;
    end.z = start->z + direction->z * length;
    far_x = dot(&end, &D_002F3D20.basis_x);
    near_x = dot(start, &D_002F3D20.basis_x);
    far_y = dot(&end, &D_002F3D20.basis_y);
    near_y = dot(start, &D_002F3D20.basis_y);
    center_x = near_x + far_x;
    extent_x = fabsf(far_x - near_x);
    center_y = near_y + far_y;
    extent_y = fabsf(far_y - near_y);
    margin = radius + 6.0f;

    x0 = (int)((((center_x - extent_x) * 0.5f - margin) - -96.0f) * (1.0f / 12.0f));
    y0 = (int)((((center_y - extent_y) * 0.5f - margin) - -48.0f) * (1.0f / 12.0f));
    x1 = (int)((((center_x + extent_x) * 0.5f + margin) - -96.0f) * (1.0f / 12.0f));
    y1 = (int)((((center_y + extent_y) * 0.5f + margin) - -48.0f) * (1.0f / 12.0f));
    x0 = x0 > 0 ? x0 : 0;
    y0 = y0 > 0 ? y0 : 0;
    x1 = x1 < 15 ? x1 : 15;
    y1 = y1 < 7 ? y1 : 7;
    columns = x1 - x0 + 1;
    rows = y1 - y0 + 1;
    if (columns < 1 || rows < 1) {
        columns = 0;
        rows = 0;
    }

    half_length = length * 0.5f;
    midpoint.x = start->x + half_length * direction->x;
    midpoint.y = start->y + half_length * direction->y;
    midpoint.z = start->z + half_length * direction->z;
    grid = D_002F3D20.grid;
    if (rows != 0)
        grid += y0 * 16 + x0;
    result = D_002F3D20.results;
    bucket = &D_002F3D20.unpartitioned;
    row = 0;
    column = columns;
    for (;;) {
        Entry *entry = bucket->entries;
        Entry *end_entry = entry + bucket->count;
        for (; entry != end_entry; ++entry) {
            Vec3 offset;
            float projection, clipped, combined;
            float distance2;
            if ((entry->flags & mask) != filter)
                continue;
            offset.x = entry->center.x - midpoint.x;
            offset.y = entry->center.y - midpoint.y;
            offset.z = entry->center.z - midpoint.z;
            projection = dot(&offset, direction);
            clipped = (projection - half_length) + fabsf(half_length + projection);
            clipped = (clipped + (half_length + half_length) -
                       fabsf((half_length + half_length) - clipped)) * 0.25f;
            combined = entry->radius + radius;
            distance2 = clipped * clipped - (projection + projection) * clipped +
                        (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
            if (distance2 < combined * combined)
                *result++ = entry;
        }
        if (column != columns) {
            bucket = grid + column++;
        } else {
            if (row == rows)
                break;
            if (row != 0)
                grid += 16;
            bucket = grid;
            ++row;
            column = 1;
        }
    }
    return result - D_002F3D20.results;
}

/* pinned, 2 linked USA placements. 932/864 bytes, 231 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Recover the lifetime of the fallback and row-end sentinel during traversal of the static geometry grid.
 */

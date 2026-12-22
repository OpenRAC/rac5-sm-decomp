/* RAC5 role
 * Symbol: func_0D9448
 * Name: BeginGridWalk
 * Kind: descriptive
 * Subsystem: Collision / Grid walk
 * Confidence: high
 * Behavior: Prepares the walk of a line through a grid of cells. It builds
 *   the center and half size of the grid box, clips the line of the given
 *   length to the box and returns 0 when it misses. Otherwise it stores the
 *   entry distance, the first and last cell limited to the grid, the step
 *   direction for each axis, the distance to the next cell border and the
 *   distance between borders. A bit of the flags is set for each axis that has
 *   no further cell; all three are set when the line stays in one cell.
 * Evidence: func_0E0188 is the test of a ray against an axis-aligned box.
 *   The arithmetic is the usual setup of a cell traversal: a border position,
 *   a reciprocal of the direction, and one step of plus or minus one for each
 *   axis; D_0016BE88 is the large value stored when the line does not move
 *   along an axis.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0D9448; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0D9448 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int x, y, z;
} Cell;

typedef struct {
    int flags;
    Cell first;
    Cell last;
    Cell step;
    float distance;
    Vec3 next;
    Vec3 advance;
} GridWalk;

typedef struct {
    char pad00[0x1C];
    Cell count;
    Vec3 cell;
    Vec3 low;
    Vec3 high;
} Grid;

extern float D_0016BE88;
extern int func_0E0188(float *enter, float *exit, const Vec3 *origin, const Vec3 *direction, const Vec3 *center,
                       const Vec3 *half, float length);

static __inline__ void Center(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

int func_0D9448(GridWalk *walk, const Vec3 *origin, const Vec3 *direction, const Grid *grid, float length)
{
    Vec3 center;
    Vec3 half;
    Vec3 first;
    Vec3 last;
    Vec3 delta;
    Vec3 first_offset;
    Vec3 last_offset;
    Vec3 border;
    float enter;
    float exit;
    int max_x;
    int max_y;
    int max_z;

    Center(&center, &grid->low, &grid->high);
    Subtract(&half, &center, &grid->low);
    if (!func_0E0188(&enter, &exit, origin, direction, &center, &half, length))
        return 0;

    enter += 0.00001f;
    exit -= 0.00001f;
    AddScaled(&first, origin, direction, enter);
    AddScaled(&last, origin, direction, exit);
    Subtract(&delta, &last, &first);
    Subtract(&first_offset, &first, &grid->low);
    Subtract(&last_offset, &last, &grid->low);
    max_x = grid->count.x - 1;
    max_y = grid->count.y - 1;
    max_z = grid->count.z - 1;
    walk->distance = enter;
    {
        int cell = (int)(first_offset.x / grid->cell.x), low = 0;

        walk->first.x = *Clamp(&cell, &low, &max_x);
    }
    {
        int cell = (int)(first_offset.y / grid->cell.y), low = 0;

        walk->first.y = *Clamp(&cell, &low, &max_y);
    }
    {
        int cell = (int)(first_offset.z / grid->cell.z), low = 0;

        walk->first.z = *Clamp(&cell, &low, &max_z);
    }
    {
        int cell = (int)(last_offset.x / grid->cell.x), low = 0;

        walk->last.x = *Clamp(&cell, &low, &max_x);
    }
    {
        int cell = (int)(last_offset.y / grid->cell.y), low = 0;

        walk->last.y = *Clamp(&cell, &low, &max_y);
    }
    {
        int cell = (int)(last_offset.z / grid->cell.z), low = 0;

        walk->last.z = *Clamp(&cell, &low, &max_z);
    }
    walk->step.x = 0;
    walk->step.y = 0;
    walk->step.z = 0;
    if (walk->first.x == walk->last.x && walk->first.y == walk->last.y && walk->first.z == walk->last.z) {
        walk->flags = 7;
    } else {
        walk->flags = 0;
        border.x = grid->low.x + grid->cell.x * (float)walk->first.x;
        border.y = grid->low.y + grid->cell.y * (float)walk->first.y;
        border.z = grid->low.z + grid->cell.z * (float)walk->first.z;
        if (delta.x < -0.00001f) {
            float inverse = 1.0f / delta.x;

            walk->step.x = -1;
            walk->next.x = (border.x - first.x) * inverse;
            walk->advance.x = -grid->cell.x * inverse;
            if (walk->first.x <= walk->last.x)
                walk->flags |= 1;
        } else if (delta.x > 0.00001f) {
            float inverse = 1.0f / delta.x;

            border.x += grid->cell.x;
            walk->step.x = 1;
            walk->next.x = (border.x - first.x) * inverse;
            walk->advance.x = grid->cell.x * inverse;
            if (walk->first.x >= walk->last.x)
                walk->flags |= 1;
        } else {
            walk->next.x = D_0016BE88;
            walk->flags |= 1;
        }
        if (delta.y < -0.00001f) {
            float inverse = 1.0f / delta.y;

            walk->step.y = -1;
            walk->next.y = (border.y - first.y) * inverse;
            walk->advance.y = -grid->cell.y * inverse;
            if (walk->first.y <= walk->last.y)
                walk->flags |= 2;
        } else if (delta.y > 0.00001f) {
            float inverse = 1.0f / delta.y;

            border.y += grid->cell.y;
            walk->step.y = 1;
            walk->next.y = (border.y - first.y) * inverse;
            walk->advance.y = grid->cell.y * inverse;
            if (walk->first.y >= walk->last.y)
                walk->flags |= 2;
        } else {
            walk->next.y = D_0016BE88;
            walk->flags |= 2;
        }
        if (delta.z < -0.00001f) {
            float inverse = 1.0f / delta.z;

            walk->step.z = -1;
            walk->next.z = (border.z - first.z) * inverse;
            walk->advance.z = -grid->cell.z * inverse;
            if (walk->first.z <= walk->last.z)
                walk->flags |= 4;
        } else if (delta.z > 0.00001f) {
            float inverse = 1.0f / delta.z;

            border.z += grid->cell.z;
            walk->step.z = 1;
            walk->next.z = (border.z - first.z) * inverse;
            walk->advance.z = grid->cell.z * inverse;
            if (walk->first.z >= walk->last.z)
                walk->flags |= 4;
        } else {
            walk->next.z = D_0016BE88;
            walk->flags |= 4;
        }
    }
    return 1;
}

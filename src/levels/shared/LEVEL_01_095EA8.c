/* RAC5 role
 * Symbol: func_095EA8
 * Name: CollectAlongSegment
 * Kind: descriptive
 * Subsystem: Collision / Spatial grid
 * Confidence: high
 * Behavior: Collects the items of a two-dimensional spatial grid whose boxes
 *   are crossed by a line segment. The segment is given by a start point, a
 *   direction and a length and is turned so that it runs toward positive x.
 *   For each row of cells it reaches, the function finds the columns covered
 *   by the segment, walks the linked nodes and the packed entries of each
 *   cell, unpacks the 10, 12 and 10 bit corners of every box whose flags match
 *   the mask, and compares entry and exit distances per axis without dividing.
 *   Item pointers are written to the output list and their number is returned.
 * Evidence: The grid, cell, node and entry layout is that of the grid insert
 *   and of the box query of the same grid. The only callees are floorf and
 *   ceilf, and callers step their list pointer by the result.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x095EA8, LEVEL_02.REL + 0x09C578,
 *   LEVEL_03.REL + 0x095AD8 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x095EA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned short flags;
} Item;

typedef struct {
    unsigned int low;
    unsigned int high;
} Box;

typedef struct Node {
    struct Node *next;
    Box box;
    Item item;
} Node;

typedef struct {
    Box box;
    unsigned short flags;
    Item *item;
} Entry;

typedef struct {
    Node *nodes;
    unsigned short first;
    unsigned short count;
} Cell;

typedef struct {
    int width;
    int height;
    Vec3 origin;
    char pad14[0x1C];
    float cell_size;
    char pad34[0x10];
    Vec3 scale;
    Vec3 unit;
    char pad5C[4];
    Cell *cells;
    Entry *entries;
} Grid;

extern float ceilf(float x);
extern float fabsf(float x);
extern float floorf(float x);

static inline void AddScaled(Vec4 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Negate(Vec4 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float TwiceMin(float a, float b)
{
    float gap = fabsf(b - a);

    return a + b - gap;
}

static inline float TwiceMax(float a, float b)
{
    float gap = fabsf(b - a);

    return a + b + gap;
}

static inline float Max(float a, float b)
{
    float gap = fabsf(b - a);

    return (a + b + gap) * 0.5f;
}

static inline float Min(float a, float b)
{
    float gap = fabsf(b - a);

    return (a + b - gap) * 0.5f;
}

static inline float Positive(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

static inline int MaxInt(int a, int b)
{
    return a >= b ? a : b;
}

static inline int MinInt(int a, int b)
{
    return b < a ? b : a;
}

static inline const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

int func_095EA8(Item **out, Grid *grid, const Vec3 *from, const Vec3 *step, int mask, int value, float length)
{
    Vec4 start;
    Vec4 end;
    Vec4 dir;
    float sign_y, sign_z;
    float dx, dy, dz;
    float start_x, start_y, start_z;
    int columns, rows;
    int first_row, last_row, row_step;
    int row;
    Item **next;
    Entry *entries;

    if (step->x < 0.0f) {
        AddScaled(&start, from, step, length);
        Copy(&end, from);
        Negate(&dir, step);
    } else {
        Copy(&dir, step);
        Copy(&start, from);
        AddScaled(&end, from, step, length);
    }
    Sub(&start, &start, &grid->origin);
    Sub(&end, &end, &grid->origin);
    sign_y = 1.0f;
    if (dir.y < 0.0f)
        sign_y = -1.0f;
    sign_z = 1.0f;
    if (dir.z < 0.0f)
        sign_z = -1.0f;
    dx = Max(dir.x, 9.999999974752427e-07f);
    dy = Max(dir.y * sign_y, 9.999999974752427e-07f);
    dz = Max(dir.z * sign_z, 9.999999974752427e-07f);
    start_x = start.x;
    start_y = start.y * sign_y;
    start_z = start.z * sign_z;
    columns = grid->width;
    rows = grid->height;
    if (dir.z < 0.0f) {
        row_step = -1;
        first_row = ((int)floorf(grid->scale.z * start.z) + 0x100) >> 9;
        last_row = ((int)ceilf(grid->scale.z * end.z) - 0x100) >> 9;
        if ((first_row < 0) | (last_row > rows - 1))
            return 0;
        last_row = MaxInt(last_row, 0);
        first_row = MinInt(first_row, rows - 1);
    } else {
        row_step = 1;
        first_row = ((int)floorf(grid->scale.z * start.z) - 0x100) >> 9;
        last_row = ((int)ceilf(grid->scale.z * end.z) + 0x100) >> 9;
        if ((last_row < 0) | (first_row > rows - 1))
            return 0;
        last_row = MinInt(last_row, rows - 1);
        first_row = MaxInt(first_row, 0);
    }
    next = out;
    entries = grid->entries;
    last_row += row_step;
    for (row = first_row; row != last_row; row += row_step) {
        float x0, x1;
        int first_column, last_column;
        int column;

        if (dir.z < 9.999999747378752e-05f) {
            x0 = start.x;
            x1 = end.x;
        } else {
            float low = row * grid->cell_size;
            float high = low + grid->cell_size;
            float t0;
            float t1;
            {
                float t = (low - start.z) / dir.z, zero = 0.0f;

                t0 = *Clamp(&t, &zero, &length);
            }
            {
                float t = (high - start.z) / dir.z, zero = 0.0f;

                t1 = *Clamp(&t, &zero, &length);
            }
            x0 = dir.x * t0 + start.x;
            x1 = dir.x * t1 + start.x;
        }
        first_column = ((int)floorf(grid->scale.x * x0) - 0x100) >> 9;
        last_column = ((int)ceilf(grid->scale.x * x1) + 0x100) >> 9;
        if (first_column >= columns)
            break;
        if (last_column >= 0) {
            int back = row * 512 - 0x100;

            last_column = MinInt(last_column, columns - 1);
            column = MaxInt(first_column, 0);
            for (; column <= last_column; column++) {
                Cell *cell = grid->cells + row * columns + column;
                int left = column * 512 - 0x100;
                Entry *entry = entries + cell->first;
                Entry *entry_end = entry + cell->count;
                Node *node = cell->nodes;

                for (;;) {
                    unsigned int low, high;
                    int flags;
                    float low_x, low_y, low_z;
                    float center_x, center_y, center_z;
                    float half_x, half_y, half_z;
                    float x, y, z;
                    float enter, leave;

                    if (node != 0) {
                        flags = node->item.flags;
                        low = node->box.low;
                        high = node->box.high;
                        *next = &node->item;
                        node = node->next;
                    } else if (entry != entry_end) {
                        flags = entry->flags;
                        low = entry->box.low;
                        high = entry->box.high;
                        *next = entry->item;
                        entry++;
                    } else {
                        break;
                    }
                    if ((flags & mask) != value)
                        continue;
                    low_x = (int)((low & 0x3FF) + left) * grid->unit.x;
                    low_y = (int)(low >> 20) * grid->unit.y;
                    low_z = (int)(((low >> 10) & 0x3FF) + back) * grid->unit.z;
                    center_x = (low_x + (int)((high & 0x3FF) + left) * grid->unit.x) * 0.5f;
                    center_y = (low_y + (int)(high >> 20) * grid->unit.y) * 0.5f;
                    center_z = (low_z + (int)(((high >> 10) & 0x3FF) + back) * grid->unit.z) * 0.5f;
                    half_x = center_x - low_x;
                    half_y = center_y - low_y;
                    half_z = center_z - low_z;
                    x = center_x - start_x;
                    y = sign_y * center_y - start_y;
                    z = sign_z * center_z - start_z;
                    enter = Positive(dy * (x - half_x));
                    leave = dy * Min(x + half_x, dx * length);
                    enter = dz * Max((y - half_y) * dx, enter);
                    leave = dz * Min((y + half_y) * dx, leave);
                    enter = TwiceMax((z - half_z) * (dx * dy), enter);
                    leave = TwiceMin((z + half_z) * (dx * dy), leave);
                    if (!(leave + 0.00048828125f < enter))
                        next++;
                }
            }
        }
    }
    return next - out;
}

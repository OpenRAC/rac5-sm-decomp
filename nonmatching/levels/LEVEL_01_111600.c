/* The grid coordinates are clamped before the linked cell records are examined.
 * The divpad build produces 648 of 712 bytes. Its first difference is at entry
 * with 174 differing words at the representative placement. Reopen after
 * recovering the original bounds and lifetime of the height and record values. */
typedef struct {
    unsigned char data[0x4c];
} Surface;

typedef struct {
    unsigned char header[0x0c];
    Surface *surfaces;
    const unsigned short *counts;
    const unsigned short *const *indices;
    unsigned char unknown_18[4];
    int width, height, depth;
    float step_x, step_y, step_z;
    float min_x, min_y, min_z;
    float max_x, max_y, max_z;
} Grid;

extern Grid *D_00206DA8;
extern const float D_002176F0;
extern int func_111210(Surface *surface, const float *position, float *distance);

static __inline__ int lesser(int value, int last)
{
    return value < last ? value : last;
}

int func_111600(const float *position, float *distance_out)
{
    Grid *grid = D_00206DA8;
    float px = position[0];
    float py, pz;
    int x, y, z;
    int best = -1;
    float nearest, row_limit;

    if (px < grid->min_x || grid->max_x < px)
        return -1;
    py = position[1];
    if (py < grid->min_y)
        return -1;
    pz = position[2];
    if (pz < grid->min_z || grid->max_z < pz)
        return -1;

    nearest = D_002176F0;
    x = lesser((int)((px - grid->min_x) / grid->step_x), grid->width - 1);
    y = lesser((int)((py - grid->min_y) / grid->step_y), grid->height - 1);
    z = lesser((int)((pz - grid->min_z) / grid->step_z), grid->depth - 1);
    row_limit = py - (grid->min_y + grid->step_y * (float)y);

    for (;;) {
        int slot;
        const unsigned short *index;
        const unsigned short *end;

        grid = D_00206DA8;
        slot = grid->width * y + grid->width * grid->height * z + x;
        index = grid->indices[slot];
        end = index + grid->counts[slot];
        for (; index < end; ++index) {
            float distance;
            if (func_111210(&D_00206DA8->surfaces[*index], position, &distance) &&
                distance < nearest) {
                best = *index;
                nearest = distance;
            }
        }
        if (y == 0 || nearest <= row_limit)
            break;
        --y;
        row_limit += D_00206DA8->step_y;
    }
    if (best >= 0 && distance_out)
        *distance_out = nearest;
    return best;
}

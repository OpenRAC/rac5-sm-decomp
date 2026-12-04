/* USA LEVEL_01.REL:0x113850, 804 bytes. Clips a grid traversal range and emits six bounds and two strides through eight pointers.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 568 linked bytes,
 * 201 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Reconstruct the three low/high/value clamp temporaries behind the address-based selects.
 */

typedef struct {
    char unknown[0x1c];
    int cells[3];
    float step[3];
    float origin[3];
    char unknown40[0xc];
    float extent[3];
} Grid;

static inline int clamp_start(int value, int last)
{
    if (value < 0)
        return 0;
    return value < last ? value : last;
}

int func_113850(int *x_start, int *x_end, int *x_step,
                int *y_start, int *y_end, int *y_step, int *z_start, int *z_end,
                Grid *grid, float *minimum, float *maximum)
{
    float min_x = minimum[0] - grid->origin[0];
    float min_y = minimum[1] - grid->origin[1];
    float min_z = minimum[2] - grid->origin[2];
    float max_x, max_y, max_z;
    int x0, x1, y0, y1, z0, z1;
    int last_x, last_y, last_z;
    int count_xy;

    if (grid->extent[0] < min_x || grid->extent[1] < min_y ||
        grid->extent[2] < min_z)
        return 0;

    max_x = maximum[0] - grid->origin[0];
    max_y = maximum[1] - grid->origin[1];
    max_z = maximum[2] - grid->origin[2];
    if (max_x < 0.0f || max_y < 0.0f || max_z < 0.0f)
        return 0;

    last_x = grid->cells[0] - 1;
    last_y = grid->cells[1] - 1;
    last_z = grid->cells[2] - 1;
    x1 = (int)(max_x / grid->step[0]);
    y1 = (int)(max_y / grid->step[1]);
    z1 = (int)(max_z / grid->step[2]);
    if (x1 >= last_x)
        x1 = last_x;
    if (y1 >= last_y)
        y1 = last_y;
    if (z1 >= last_z)
        z1 = last_z;

    x0 = clamp_start((int)(min_x / grid->step[0]), last_x);
    y0 = clamp_start((int)(min_y / grid->step[1]), last_y);
    z0 = clamp_start((int)(min_z / grid->step[2]), last_z);
    count_xy = grid->cells[0] * grid->cells[1];
    *x_start = z0 * count_xy;
    *x_end = (z1 + 1) * count_xy;
    *x_step = count_xy;
    *y_start = y0 * grid->cells[0];
    *y_end = (y1 + 1) * grid->cells[0];
    *y_step = grid->cells[0];
    *z_start = x0;
    *z_end = x1 + 1;
    return 1;
}

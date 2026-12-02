/*
 * USA LEVEL_01.REL candidate [0x094FD0, 0x095128).
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 304 / 344 bytes.
 * First differing word at +0x0.
 * Recover the grid aggregate and paired-coordinate lifetimes. The divpad
 * route reproduces the two division latency words, with the frame size and
 * operation order still different.
 */
typedef struct {
    float x;
    float z;
} Pair;

struct Grid {
    int count[2];
    float low[3];
    float high[3];
    float span[3];
    Pair step;
    Pair inverse;
    Pair half_inverse;
    float inverse_x_scaled;
    float units_per_height;
    float inverse_z_scaled;
    float step_x_scaled;
    float height_per_unit;
    float step_z_scaled;
    float height;
};

extern void func_094EA0(float, float *, float *, float *, int *, float *,
                        float *, float *);

void func_094FD0(struct Grid *grid, float low[], float high[], Pair *step,
                 float height)
{
    float dy;

    func_094EA0(height, grid->low, grid->high, &grid->inverse.x, grid->count,
                low, high, &step->x);
    grid->half_inverse.x = 0.5f * grid->inverse.x;
    grid->span[0] = grid->high[0] - grid->low[0];
    grid->half_inverse.z = 0.5f * grid->inverse.z;
    grid->span[1] = grid->high[1] - grid->low[1];
    grid->span[2] = grid->high[2] - grid->low[2];
    grid->step = *step;
    grid->height = height;

    dy = grid->high[1] - grid->low[1];
    grid->inverse_x_scaled = grid->inverse.x * 512.0f;
    grid->inverse_z_scaled = grid->inverse.z * 512.0f;
    grid->height_per_unit = dy * (1.0f / 4096.0f);
    grid->step_z_scaled = grid->step.z * (1.0f / 512.0f);
    grid->units_per_height = 4096.0f / dy;
    grid->step_x_scaled = grid->step.x * (1.0f / 512.0f);
}

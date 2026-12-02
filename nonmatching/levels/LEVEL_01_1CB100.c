/* USA LEVEL_01.REL:1CB100. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 1148 of 1168 bytes, 267 differing words. First byte at +0x0.
 * Reopen when the CrateShared.cpp grid metadata and signedness of cell offsets
 * are recovered from another consumer, then the measured division-lowering
 * control can be revisited.
 */

typedef struct {
    char pad_00[0x30];
    float x, y, z;
    char pad_3c[0x28];
    unsigned int flags;
    char pad_68[0x18];
} Crate;

typedef struct {
    unsigned short *offsets;
    unsigned char *indices;
    int width, depth;
    float min_x, min_z;
    float step_x, step_z;
    float inverse_x, inverse_z;
} CrateGrid;

extern char D_0022A410[];
extern float ceilf(float value);
extern void *func_10F7A0(unsigned int size, int type, char *file, unsigned int line);

void func_1CB100(CrateGrid *grid, const Crate *crates, int count, float margin)
{
    float min_x = 1.0e30f;
    float max_x = -1.0e30f;
    float min_z = 1.0e30f;
    float max_z = -1.0e30f;
    float span_x, span_z, step_x, step_z;
    const Crate *end = crates + count;
    const Crate *crate;
    unsigned short *offsets, *out_offset;
    unsigned char *indices, *out_index;
    int active = 0, total = 0;
    int width, depth, x, z;

    for (crate = crates; crate != end; ++crate) {
        if (crate->flags & 1u) {
            if (crate->x < min_x) min_x = crate->x;
            if (crate->z < min_z) min_z = crate->z;
            if (max_x < crate->x) max_x = crate->x;
            if (max_z < crate->z) max_z = crate->z;
            ++active;
        }
    }
    if (active == 0) {
        span_x = span_z = 1.0f;
    } else {
        float dx = max_x - min_x;
        float dz = max_z - min_z;
        float minimum_x = 1.0f;
        float minimum_z = 1.0f;

        span_x = *(1.0f < dx ? &dx : &minimum_x);
        span_z = *(1.0f < dz ? &dz : &minimum_z);
    }

    width = (int)ceilf(span_x * (1.0f / margin));
    depth = (int)ceilf(span_z * (1.0f / margin));
    step_x = span_x * (1.0f / (float)width);
    step_z = span_z * (1.0f / (float)depth);

    offsets = func_10F7A0((width * depth * 2) | 1, 0, D_0022A410, 0x283);
    out_offset = offsets;
    for (z = 0; z != depth; ++z) {
        float start_z = min_z + (float)z * step_z;
        for (x = 0; x != width; ++x) {
            float start_x = min_x + (float)x * step_x;
            int hits = 0;

            for (crate = crates; crate != end; ++crate) {
                if ((crate->flags & 1u) &&
                    start_x - margin <= crate->x && crate->x <= start_x + step_x + margin &&
                    start_z - margin <= crate->z && crate->z <= start_z + step_z + margin)
                    ++hits;
            }
            *out_offset++ = (unsigned short)hits;
            total += hits;
        }
    }

    indices = func_10F7A0(total + 1, 0, D_0022A410, 0x2a7);
    out_offset = offsets;
    out_index = indices;
    for (z = 0; z != depth; ++z) {
        float start_z = min_z + (float)z * step_z;
        for (x = 0; x != width; ++x) {
            float start_x = min_x + (float)x * step_x;
            *out_offset++ = (unsigned short)(out_index - indices);
            for (crate = crates; crate != end; ++crate) {
                if ((crate->flags & 1u) &&
                    start_x - margin <= crate->x && crate->x <= start_x + step_x + margin &&
                    start_z - margin <= crate->z && crate->z <= start_z + step_z + margin)
                    *out_index++ = (unsigned char)(crate - crates);
            }
        }
    }
    *out_offset = (unsigned short)(out_index - indices);

    grid->offsets = offsets;
    grid->width = width;
    grid->depth = depth;
    grid->min_x = min_x;
    grid->min_z = min_z;
    grid->step_x = step_x;
    grid->step_z = step_z;
    grid->indices = indices;
    grid->inverse_z = 1.0f / step_z;
    grid->inverse_x = 1.0f / step_x;
}

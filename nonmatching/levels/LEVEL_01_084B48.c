/* USA LEVEL_01.REL:0x084B48, 896-byte candidate.
 * GNU EE division-padding route at -O2 -G0 links 852 bytes in 14 reviewed
 * placements. The first differing word is +0x00. The three sqrtf fallbacks
 * are displaced. Retry with evidence for the point scratch representation
 * and the original switch joins.
 */
typedef struct {
    float component[4];
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    int unknown;
    Matrix from_local;
    Matrix to_local;
    unsigned char shape;
} Region;

extern float sqrtf(float);

static __inline__ float length3(const Vec4 *v)
{
    return sqrtf(v->component[0] * v->component[0]
               + v->component[1] * v->component[1]
               + v->component[2] * v->component[2]);
}

int func_084B48(const Region *region, float *x, float *y)
{
    const Matrix *inverse = &region->to_local;
    float p[2];
    int accepted = 0;

    p[0] = *x * inverse->row[0].component[0]
         + *y * inverse->row[2].component[0]
         + inverse->row[3].component[0];
    p[1] = *x * inverse->row[0].component[2]
         + *y * inverse->row[2].component[2]
         + inverse->row[3].component[2];

    switch (region->shape) {
    case 0:
        accepted = -0.9999f < p[0] && p[0] < 0.9999f
                && -0.9999f < p[1] && p[1] < 0.9999f;
        if (accepted) {
            float x_scale = length3(&region->from_local.row[0]);
            float y_scale = length3(&region->from_local.row[2]);
            float low_x = x_scale * (p[0] + 1.0f);
            float high_x = x_scale * (1.0f - p[0]);
            float low_y = y_scale * (p[1] + 1.0f);
            float nearest = low_x;
            int side = 1;

            if (high_x < low_x) {
                nearest = high_x;
                side = 2;
            }
            if (low_y < nearest) {
                nearest = low_y;
                side = 5;
            }
            if (y_scale * (1.0f - p[1]) < nearest)
                side = 6;
            accepted = side;
            switch (side) {
            case 1: p[0] = -1.0f; break;
            case 2: p[0] = 1.0f; break;
            case 5: p[1] = -1.0f; break;
            case 6: p[1] = 1.0f; break;
            }
        }
        break;
    case 2:
        {
            float squared = p[0] * p[0] + p[1] * p[1];

            if (squared < 0.9999f) {
                float scale = 1.0f / sqrtf(squared);

                accepted = 1;
                p[0] *= scale;
                p[1] *= scale;
            }
        }
        break;
    }

    if (accepted) {
        const Matrix *forward = &region->from_local;

        *x = p[0] * forward->row[0].component[0]
           + p[1] * forward->row[2].component[0]
           + forward->row[3].component[0];
        *y = p[0] * forward->row[0].component[2]
           + p[1] * forward->row[2].component[2]
           + forward->row[3].component[2];
    }
    return accepted;
}

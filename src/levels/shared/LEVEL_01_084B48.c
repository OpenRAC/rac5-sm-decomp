/* RAC5 role
 * Symbol: func_084B48
 * Name: PushPointOutOfRegion
 * Kind: descriptive
 * Subsystem: Collision / Regions
 * Confidence: high
 * Behavior: Maps a horizontal point into the local square of a region. For a
 *   rectangular region that contains the point, the nearest edge is found with
 *   the region's real side lengths, the point is moved onto that edge and the
 *   edge code 1, 2, 5 or 6 is returned. For a round region the point is moved
 *   radially onto the unit circle and 1 is returned. The moved point is
 *   written back in world space; for a point outside or another region kind
 *   nothing changes and 0 is returned.
 * Evidence: The matrix at offset 0x44 maps the point in and the matrix at
 *   offset 4 maps it back; the tests compare each coordinate with 0.9999, and
 *   the lengths of the two horizontal axes weight the four edge distances. The
 *   kind byte at offset 0x88 selects rectangle (0) or circle (2); kind 1 is
 *   rejected.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x084B48, LEVEL_02.REL + 0x08B4A0,
 *   LEVEL_03.REL + 0x0849C8 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x084B48 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad0[4];
    Matrix to_world;
    Matrix to_local;
    char pad84[4];
    unsigned char kind;
} Region;

extern float sqrtf(float x);

static __inline__ float Length3(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ void MapPlane(Matrix *t, float x, float z, float *out_x, float *out_z)
{
    *out_x = x * t->m[0] + z * t->m[8] + t->m[12];
    *out_z = x * t->m[2] + z * t->m[10] + t->m[14];
}

unsigned char func_084B48(Region *region, float *px, float *pz)
{
    Matrix *frame;
    float p[2];
    unsigned char side;

    frame = &region->to_local;
    MapPlane(frame, *px, *pz, &p[0], &p[1]);
    switch (region->kind) {
    case 0:
        side = -0.9999f < p[0] && p[0] < 0.9999f && -0.9999f < p[1] && p[1] < 0.9999f;
        if (side != 0) {
            float size_x = Length3(&region->to_world.m[0]);
            float size_z = Length3(&region->to_world.m[8]);
            float nearest = size_x * (p[0] + 1.0f);
            float distance = size_x * (1.0f - p[0]);

            side = 1;
            if (distance < nearest) {
                nearest = distance;
                side = 2;
            }
            distance = size_z * (p[1] + 1.0f);
            if (distance < nearest) {
                nearest = distance;
                side = 5;
            }
            distance = size_z * (1.0f - p[1]);
            if (distance < nearest) {
                side = 6;
            }
            switch (side) {
            case 1:
                p[0] = -1.0f;
                break;
            case 2:
                p[0] = 1.0f;
                break;
            case 5:
                p[1] = -1.0f;
                break;
            case 6:
                p[1] = 1.0f;
                break;
            }
        }
        break;
    case 2: {
        float squared = p[0] * p[0] + p[1] * p[1];

        side = squared < 0.9999f;
        if (side != 0) {
            float scale = 1.0f / sqrtf(squared);

            p[0] = p[0] * scale;
            p[1] = p[1] * scale;
        }
        break;
    }
    case 1:
        return 0;
    default:
        return 0;
    }
    if (side != 0) {
        frame = &region->to_world;
        MapPlane(frame, p[0], p[1], px, pz);
    }
    return side;
}

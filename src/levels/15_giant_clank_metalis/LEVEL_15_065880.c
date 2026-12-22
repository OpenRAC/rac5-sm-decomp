/* RAC5 role
 * Symbol: func_065880
 * Name: GrowSphereToEnclose
 * Kind: descriptive
 * Subsystem: Giant Clank / Bounding volumes
 * Confidence: high
 * Behavior: Enlarges a sphere, given as center and radius, so that it also
 *   encloses a second sphere. When the centers differ it takes the outermost
 *   point of each sphere along the line through both centers, moves the center
 *   to the middle of these two points and sets the radius to half their
 *   distance. When the centers coincide only the radius changes, to the larger
 *   of the two.
 * Evidence: The branch without a direction computes the maximum of the two
 *   radii as half of sum plus absolute difference, and the normalization
 *   helper rejects squared lengths below 2.3841858e-07. Which spheres are
 *   merged depends on the caller, which is not described yet.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x065880, LEVEL_21.REL + 0x065880; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x065880 */
typedef struct Sphere {
    float center[3];
    float radius;
} Sphere;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void AddScaled3(float *out, const float *base, const float *dir, float scale)
{
    out[0] = base[0] + dir[0] * scale;
    out[1] = base[1] + dir[1] * scale;
    out[2] = base[2] + dir[2] * scale;
}

static __inline__ void Middle3(float *out, const float *a, const float *b)
{
    out[0] = (a[0] + b[0]) * 0.5f;
    out[1] = (a[1] + b[1]) * 0.5f;
    out[2] = (a[2] + b[2]) * 0.5f;
}

static __inline__ float Distance3(const float *a, const float *b)
{
    float dx = a[0] - b[0];
    float dy = a[1] - b[1];
    float dz = a[2] - b[2];

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ unsigned char Normalize3(float *out, const float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.3841858e-07f)
        return 0;
    len = sqrtf(len);
    inv = 1.0f / len;
    out[0] = inv * v[0];
    out[1] = inv * v[1];
    out[2] = inv * v[2];
    return 1;
}

void func_065880(Sphere *s, const float *center, float radius)
{
    float delta[4];
    float dir[4];
    float far[4];
    float near[4];

    Sub3(delta, s->center, center);
    if (Normalize3(dir, delta)) {
        AddScaled3(far, center, dir, -radius);
        AddScaled3(near, s->center, dir, s->radius);
        Middle3(s->center, far, near);
        s->radius = Distance3(near, s->center);
    } else {
        s->radius = (s->radius + radius + fabsf(radius - s->radius)) * 0.5f;
    }
}

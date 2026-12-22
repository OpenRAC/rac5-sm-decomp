/* RAC5 role
 * Symbol: func_014248
 * Name: SpringForwardAndRebuildBasis
 * Kind: descriptive
 * Subsystem: Vector math / Orientation
 * Confidence: high
 * Behavior: Moves the third axis of a basis toward a target direction with a
 *   damped spring whose speed per component is clamped, for up to two steps
 *   depending on the frame time. Then normalizes that axis, rebuilds the first
 *   axis as the cross product of the given up vector with it, normalizes that
 *   too, and rebuilds the second axis from the other two; the speed vector is
 *   updated in place.
 * Evidence: The step count comes from the frame time D_001DE61C times
 *   59.998802 capped at two, and the normalizations go through sqrtf with a
 *   small length threshold. The three settings act as stiffness, damping and
 *   maximum speed; the caller's object class is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x014248; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x014248 */
typedef struct {
    float right[3];
    float pad_0C;
    float up[3];
    float pad_1C;
    float forward[3];
} Basis;

extern float D_001DE61C;
extern float sqrtf(float x);

static __inline__ const int *MinRef(const int *x, const int *y)
{
    return *x < *y ? x : y;
}

static __inline__ void Spring(float *pos, float tgt, float *vel, float k0, float k1, float k2)
{
    int n;
    int two;
    int cnt;
    float v;

    two = 2;
    n = (int)(D_001DE61C * 59.998802f);
    cnt = *MinRef(&n, &two);
    if (cnt > 0) {
        do {
            v = (tgt - *pos) * k0 - *vel * k1;
            *vel = v;
            if (v > k2)
                *vel = k2;
            else if (v < -k2)
                *vel = -k2;
            *pos += *vel;
        } while (--cnt);
    }
}

static __inline__ void SpringVector(float *value, const float *target, float *speed, const float *setting)
{
    Spring(&value[0], target[0], &speed[0], setting[0], setting[1], setting[2]);
    Spring(&value[1], target[1], &speed[1], setting[0], setting[1], setting[2]);
    Spring(&value[2], target[2], &speed[2], setting[0], setting[1], setting[2]);
}

static __inline__ void Normalize(float *v)
{
    float length;
    float scale;

    length = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(length < 2.3841858e-07f)) {
        length = sqrtf(length);
        scale = 1.0f / length;
        v[0] *= scale;
        v[1] *= scale;
        v[2] *= scale;
    }
}

static __inline__ void Cross(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

void func_014248(Basis *basis, float *speed, float *target, float *setting, float *up)
{
    SpringVector(basis->forward, target, speed, setting);
    Normalize(basis->forward);
    Cross(basis->right, up, basis->forward);
    basis->pad_0C = 0.0f;
    Normalize(basis->right);
    Cross(basis->up, basis->forward, basis->right);
    basis->pad_1C = 0.0f;
}

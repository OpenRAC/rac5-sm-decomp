/* USA LEVEL_01.REL:0x016A98. gnu-ee-trial-divpad links 1156 of 1236 bytes.
 * 274 differing words, first at +0x0. No matching credit.
 * Compare the paired clamp paths and the transform temporaries around both normalizations.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 value;
    float w;
} Vec4;

typedef struct {
    Vec4 x, y, z, position;
} Matrix;

typedef struct {
    char reserved[0x30];
    Vec3 position;
    char reserved_3c[0x2f8];
    const Matrix *subject;
    char reserved_338[8];
    float threshold;
} TrackingState;

extern TrackingState D_00235140;
extern float sqrtf(float);
extern void func_126628(Matrix *, const Matrix *);
extern void func_125D40(Vec3 *, const Matrix *, const Vec3 *);
extern void func_1277C8(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern void func_1232B8(Matrix *, const Matrix *, const Matrix *, float);

static __inline__ void normalize(Vec3 *v)
{
    float length_sq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length_sq < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(length_sq);
        v->x *= scale;
        v->z *= scale;
        v->y *= scale;
    }
}

static __inline__ void constrain(float *value, float *velocity, float upper, float lower)
{
    if (upper < *value) {
        *value = upper;
        if (0.0f < *velocity) {
            *velocity *= -0.1f;
        }
    }
    if (*value < lower) {
        *value = lower;
        if (*velocity < 0.0f) {
            *velocity *= -0.1f;
        }
    }
}

void func_016A98(const Matrix *subject, const Matrix *reference, Matrix *result, Vec3 *velocity,
                 float track, float blend, float relative, float damping, float weight,
                 float x_upper, float x_lower, float z_upper, float z_lower)
{
    Vec3 correction;
    Vec3 direction;
    Matrix inverse;
    Matrix target;

    if (D_00235140.subject == subject && D_00235140.threshold <= weight) {
        correction.x = (D_00235140.position.x - reference->position.value.x) * track;
        correction.y = track * 0.0f;
        correction.z = (D_00235140.position.z - reference->position.value.z) * track;
    } else {
        correction.x = 0.0f;
        correction.y = 0.0f;
        correction.z = 0.0f;
    }

    correction.x += (reference->y.value.x - result->y.value.x) * relative;
    correction.y += relative * 0.0f;
    correction.z += (reference->y.value.z - result->y.value.z) * relative;
    velocity->x = velocity->x * damping + correction.x;
    velocity->z = velocity->z * damping + correction.z;
    velocity->y = velocity->y * damping + correction.y;

    direction.x = result->y.value.x + velocity->x;
    direction.y = result->y.value.y + velocity->y;
    direction.z = result->y.value.z + velocity->z;
    func_126628(&inverse, reference);
    func_125D40(&direction, &inverse, &direction);
    func_125D40(velocity, &inverse, velocity);

    normalize(&direction);
    constrain(&direction.x, &velocity->x, x_upper, -x_lower);
    constrain(&direction.z, &velocity->z, z_upper, -z_lower);

    func_125D40(&direction, reference, &direction);
    func_125D40(velocity, reference, velocity);
    normalize(&direction);
    func_1277C8(&target.x.value, &target.z.value, &direction,
                &reference->z.value, &reference->x.value);
    target.y.value = direction;
    target.x.w = 0.0f;
    target.y.w = 0.0f;
    target.z.w = 0.0f;
    target.position.w = 1.0f;
    func_1232B8(result, result, &target, blend);
}

/* RAC5 role
 * Symbol: func_017240
 * Name: UpdateTiltSpring
 * Kind: descriptive
 * Subsystem: Moby / Tilt spring
 * Confidence: medium
 * Behavior: Turns the up vector of a transform toward the up vector of a
 *   reference frame with a damped spring. The pull is the horizontal
 *   difference of the two up vectors times one factor, plus the horizontal
 *   distance to the player position times another when the player stands on
 *   the subject. The new up vector and the velocity are taken into the
 *   reference frame, each of the two horizontal components is limited to its
 *   own upper and lower bound, with the velocity reversed to a tenth on
 *   contact, and the result is blended into the transform.
 * Evidence: D_0024AA40 is the player record: its word at +0x334 is compared
 *   with the first argument and the float at +0x340 with the weight parameter.
 *   func_129608 inverts a rotation, func_128D48 rotates a vector, func_12A7A8
 *   builds two axes from the up vector and func_126680 blends two matrices by
 *   slerp. LEVEL_01 0x1A07B8 calls it for a boss platform; the meaning of the
 *   float at +0x340 is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x017240; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x017240 */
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

extern TrackingState D_0024AA40;
extern float sqrtf(float);
extern void func_129608(Matrix *, const Matrix *, int);
extern void func_128D48(Vec3 *, const Matrix *, const Vec3 *);
extern void func_12A7A8(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern void func_126680(Matrix *, const Matrix *, const Matrix *, float);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length_sq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (length_sq < 2.3841858e-7f)
        return;
    length = Sqrt(length_sq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void MakeBasis(Matrix *out, const Vec3 *up, const Matrix *reference)
{
    func_12A7A8(&out->x.value, &out->z.value, up, &reference->z.value, &reference->x.value);
    Copy(&out->y.value, up);
}

void func_017240(const Matrix *subject, const Matrix *reference, Matrix *result, Vec3 *velocity,
                 float track, float blend, float relative, float damping, float weight,
                 float x_upper, float x_lower, float z_upper, float z_lower)
{
    Matrix target;
    Vec3 force;
    Vec3 pull;
    Vec3 direction;
    Matrix inverse;

    if (D_0024AA40.subject == subject && D_0024AA40.threshold <= weight) {
        Sub(&force, &D_0024AA40.position, &reference->position.value);
        force.y = 0.0f;
        Scale(&force, &force, track);
    } else {
        Set(&force, 0.0f, 0.0f, 0.0f);
    }
    Sub(&pull, &reference->y.value, &result->y.value);
    pull.y = 0.0f;
    Scale(&pull, &pull, relative);
    Add(&force, &force, &pull);
    Scale(velocity, velocity, damping);
    Add(velocity, velocity, &force);
    Add(&direction, &result->y.value, velocity);
    func_129608(&inverse, reference, 0);
    func_128D48(&direction, &inverse, &direction);
    func_128D48(velocity, &inverse, velocity);
    Normalize(&direction);
    if (direction.x > x_upper) {
        direction.x = x_upper;
        if (velocity->x > 0.0f)
            velocity->x *= -0.1f;
    }
    if (direction.x < -x_lower) {
        direction.x = -x_lower;
        if (velocity->x < 0.0f)
            velocity->x *= -0.1f;
    }
    if (direction.z > z_upper) {
        direction.z = z_upper;
        if (velocity->z > 0.0f)
            velocity->z *= -0.1f;
    }
    if (direction.z < -z_lower) {
        direction.z = -z_lower;
        if (velocity->z < 0.0f)
            velocity->z *= -0.1f;
    }
    func_128D48(&direction, reference, &direction);
    func_128D48(velocity, reference, velocity);
    Normalize(&direction);
    MakeBasis(&target, &direction, reference);
    target.x.w = 0.0f;
    target.y.w = 0.0f;
    target.z.w = 0.0f;
    target.position.w = 1.0f;
    func_126680(result, result, &target, blend);
}

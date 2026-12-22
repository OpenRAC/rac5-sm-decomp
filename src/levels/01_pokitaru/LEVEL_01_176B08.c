/* RAC5 role
 * Symbol: func_176B08
 * Name: PlaceOrbitingPart
 * Kind: descriptive
 * Subsystem: Effects / Orbiting parts
 * Confidence: medium
 * Behavior: Computes the transform of one part that sits on a circle around
 *   an object. The position on the circle comes from the part's radius, angle
 *   and height, plus an optional sine wobble whose size, speed and phase are
 *   unpacked from random bytes stored in the part and scaled by the
 *   parameters. The forward axis follows the circle in either direction, the
 *   other two axes come from cross products with a fixed up vector, and all
 *   axes are scaled. The scale is a fade that depends on where the angle lies
 *   in the period, and the fade is returned.
 * Evidence: The bytes are mapped to 0.7..1.0 and to -pi..pi, the wobble
 *   speeds are converted from degrees and multiplied by a frame count over 30,
 *   func_125E78 and func_125D40 transform a point and a direction by the
 *   object's matrix, and func_017028 and func_016F70 turn a position in a
 *   range into a fade value and a color alpha. Which effect owns the parts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x176B08; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x176B08 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

typedef struct {
    char pad_00[8];
    float fade;
    char pad_0C[2];
    unsigned char reversed;
    char pad_0F[5];
    Vec3 wobble_size;
    Vec3 wobble_speed;
    char pad_2C[8];
    float scale;
} OrbitParams;

typedef struct {
    float period;
} OrbitState;

typedef struct {
    Mat4 matrix;
    char pad_40[0x14];
    OrbitParams *params;
    OrbitState *state;
    char pad_5C[0xC];
    unsigned int color;
    char pad_6C[4];
    float frames;
} Object;

typedef struct {
    Object *object;
    char pad_04[4];
    float radius;
    float angle;
    float height;
    unsigned char speed_x;
    unsigned char speed_y;
    unsigned char speed_z;
    unsigned char phase_x;
    unsigned char phase_y;
    unsigned char phase_z;
    unsigned char size_x;
    unsigned char size_z;
} OrbitPart;

extern const Vec3 D_00217E88;

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern void func_016F70(unsigned int *color, float position, float fade);
extern void func_017028(float *out, float position, float fade);
extern void func_125D40(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern void func_125E78(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern void func_128CB0(Transform *out, Transform *in, int mode, float x, float y, float z);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void ToRadians(Vec3 *out, const Vec3 *in)
{
    out->x = in->x * 3.1415927410125732f / 180.0f;
    out->y = in->y * 3.1415927410125732f / 180.0f;
    out->z = in->z * 3.1415927410125732f / 180.0f;
}

static __inline__ void Multiply(Vec3 *v, const Vec3 *by)
{
    v->x *= by->x;
    v->y *= by->y;
    v->z *= by->z;
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ void Add(Vec3 *v, const Vec3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Unpack(unsigned char value, float low, float high)
{
    return (float)value * ((high - low) * 0.003921568859368563f) + low;
}

static __inline__ float WrapAngle(float angle)
{
    float r = fmodf(angle, 6.2831854820251465f);

    if (r < -3.1415927410125732f) {
        r += 6.2831854820251465f;
    } else if (r >= 3.1415927410125732f) {
        r -= 6.2831854820251465f;
    }
    return r;
}

static __inline__ float WrapPositive(float angle)
{
    float r = fmodf(angle, 6.2831854820251465f);

    if (r < 0.0f) {
        r += 6.2831854820251465f;
    }
    return r;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        Scale(v, 1.0f / Sqrt(square));
    }
}

static __inline__ void GetWeight(float *weight, const OrbitParams *params, float position)
{
    *weight = 1.0f;
    func_017028(weight, position, params->fade);
}

float func_176B08(OrbitPart *part, Transform *out)
{
    Object *object = part->object;
    OrbitParams *params = object->params;
    OrbitState *state = object->state;
    Vec3 offset;
    float weight;
    float angle;
    float position;
    float scale;

    if ((params->wobble_size.x != 0.0f || params->wobble_size.y != 0.0f || params->wobble_size.z != 0.0f)
        && (params->wobble_speed.x != 0.0f || params->wobble_speed.y != 0.0f || params->wobble_speed.z != 0.0f)) {
        Vec3 size;
        Vec3 speed;
        Vec3 phase;
        Vec3 rate;

        Set(&size, Unpack(part->size_x, 0.0f, 1.0f), 1.0f, Unpack(part->size_z, 0.0f, 1.0f));
        Set(&speed, Unpack(part->speed_x, 0.7f, 1.0f), Unpack(part->speed_y, 0.7f, 1.0f), Unpack(part->speed_z, 0.7f, 1.0f));
        Set(&phase, Unpack(part->phase_x, -3.1415927410125732f, 3.1415927410125732f),
            Unpack(part->phase_y, -3.1415927410125732f, 3.1415927410125732f),
            Unpack(part->phase_z, -3.1415927410125732f, 3.1415927410125732f));
        ToRadians(&rate, &params->wobble_speed);
        Multiply(&speed, &rate);
        Scale(&speed, object->frames * 0.03333333507180214f);
        Add(&phase, &speed);
        phase.x = WrapAngle(phase.x);
        phase.y = WrapAngle(phase.y);
        phase.z = WrapAngle(phase.z);
        offset.x = sinf(phase.x);
        offset.y = sinf(phase.y);
        offset.z = sinf(phase.z);
        Multiply(&offset, &size);
    } else {
        Set(&offset, 0.0f, 0.0f, 0.0f);
    }
    out->position.y = part->height + offset.y;
    out->position.x = part->radius * sinf(part->angle) + offset.x;
    out->position.z = part->radius * cosf(part->angle) + offset.z;
    func_125E78(&out->position, &object->matrix, &out->position);
    if (params->reversed) {
        angle = part->angle - 1.5707963705062866f;
    } else {
        angle = part->angle + 1.5707963705062866f;
    }
    angle = WrapAngle(angle);
    out->forward.x = sinf(angle);
    out->forward.z = cosf(angle);
    out->forward.y = 0.0f;
    func_125D40(&out->forward, &object->matrix, &out->forward);
    Cross(&out->right, &D_00217E88, &out->forward);
    Normalize(&out->right);
    Cross(&out->up, &out->forward, &out->right);
    position = WrapPositive(part->angle + 3.1415927410125732f) / state->period;
    func_016F70(&object->color, position, params->fade);
    GetWeight(&weight, params, position);
    scale = weight * params->scale * 3.0517578125e-05f;
    func_128CB0(out, out, 0, scale, scale, scale);
    return weight;
}

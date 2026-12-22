/* RAC5 role
 * Symbol: func_0320D8
 * Name: SteerTowardPoint
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Computes the signed angle between the object's forward direction
 *   and the direction to the point (x, z) and writes a steering value of 1 or
 *   -1, keeping 1 while the current turn already covers the angle. The second
 *   output is the throttle: -1 when the reverse flag is set, otherwise 1,
 *   except that it is also -1 when the point lies inside the turning circle
 *   given by speed and turn rate.
 * Evidence: LEVEL_04:032438 passes the two outputs straight on as the
 *   steering and throttle arguments of LEVEL_04:0x031D58. The factor 10 on the
 *   turn field is a constant of the original whose origin is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0320D8, LEVEL_08.REL + 0x035350; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x0320D8 */
typedef struct Vec2 {
    float x, z;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object {
    char pad_00[0x20];
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Motion {
    float speed_00;
    float turn_04;
} Motion;

typedef struct Tuning {
    char pad_00[8];
    float turn_rate_08;
} Tuning;

extern float sqrtf(float x);
extern float acosf(float x);

static __inline__ float SetLength(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float Dot(Vec2 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Cross(Vec2 *a, Vec3 *b)
{
    return b->z * a->x - b->x * a->z;
}

void func_0320D8(Motion *motion, Object *object, float *out, Tuning *tuning, int reverse, float x, float z)
{
    Vec2 heading;
    Vec2 offset = { 0 };
    float length;
    float cosine;
    float angle;
    float side;
    float limit;
    float steer;

    offset.x = x - object->position_30.x;
    offset.z = z - object->position_30.z;
    heading = offset;
    length = SetLength(&heading, 1.0f);
    {
        float dot = Dot(&heading, &object->forward_20);
        float low = -1.0f;
        float high = 1.0f;

        cosine = *Clamp(&dot, &low, &high);
    }
    angle = acosf(cosine);
    side = Cross(&heading, &object->forward_20);
    if (side > 0.0f)
        angle = -angle;
    limit = motion->turn_04 * 10.0f * tuning->turn_rate_08;
    steer = 1.0f;
    if (!((angle > 0.0f && motion->turn_04 > 0.0f && angle < limit)
          || (angle < 0.0f && motion->turn_04 < 0.0f && limit < angle))) {
        if (angle < 0.0f)
            steer = -1.0f;
    }
    if (reverse) {
        out[0] = steer;
        out[1] = -1.0f;
        return;
    }
    out[1] = 1.0f;
    if (motion->speed_00 > 0.0f) {
        float ahead = cosine * length;
        float radius = motion->speed_00 / tuning->turn_rate_08;

        if (ahead > 0.0f && ahead < radius) {
            float beside = __builtin_fabsf(side * length);

            if (radius - sqrtf(radius * radius - ahead * ahead) < beside)
                out[1] = -1.0f;
        }
    }
    out[0] = steer;
}

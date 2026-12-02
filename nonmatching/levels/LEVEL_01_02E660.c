/* USA LEVEL_01.REL:0x02E660. gnu-ee-trial-divpad links 1164 of 1260 bytes.
 * 284 differing words, first at +0x8. No matching credit.
 * Recover the vector lifetimes in both normalization branches and the final angle clamp.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char reserved[4];
    Vec3 velocity;
    Vec3 axis;
    float sine;
    float cosine;
    char reserved_24[4];
    Vec3 normal;
} Motion;

typedef struct {
    char reserved[8];
    float tangent_factor;
    float normal_factor;
    float steering;
    float neutral_factor;
} MotionParams;

extern float sqrtf(float);
extern float atan2f(float, float);
extern float cosf(float);

static __inline__ float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_02E660(Motion *motion, const MotionParams *params, float step)
{
    Vec3 tangent;
    Vec3 desired;
    Vec3 axis;
    float normal_speed = dot(&motion->velocity, &motion->normal);
    float length_sq;
    float inv_length;
    float angle;

    tangent.x = motion->velocity.x - motion->normal.x * normal_speed;
    tangent.y = motion->velocity.y - motion->normal.y * normal_speed;
    tangent.z = motion->velocity.z - motion->normal.z * normal_speed;
    cross(&desired, &motion->axis, &motion->normal);
    length_sq = dot(&desired, &desired);
    if (!(length_sq < 0x1p-22f)) {
        float blend;
        inv_length = 1.0f / sqrtf(length_sq);
        desired.x *= inv_length;
        desired.y *= inv_length;
        desired.z *= inv_length;
        angle = atan2f(motion->sine, motion->cosine) * step * params->steering;
        blend = 1.0f - params->steering;
        tangent.x = tangent.x * blend + desired.x * angle;
        tangent.y = tangent.y * blend + desired.y * angle;
        tangent.z = tangent.z * blend + desired.z * angle;
    }

    normal_speed *= params->normal_factor;
    tangent.x *= params->tangent_factor;
    tangent.y *= params->tangent_factor;
    tangent.z *= params->tangent_factor;
    motion->velocity.x = tangent.x - motion->normal.x * normal_speed;
    motion->velocity.y = tangent.y - motion->normal.y * normal_speed;
    motion->velocity.z = tangent.z - motion->normal.z * normal_speed;

    cross(&axis, &motion->normal, &tangent);
    length_sq = dot(&axis, &axis);
    if (length_sq < 0x1p-22f) {
        float sine = motion->sine * params->neutral_factor;
        float cosine = motion->cosine * params->neutral_factor + (1.0f - params->neutral_factor);
        inv_length = 1.0f / sqrtf(cosine * cosine + sine * sine);
        motion->sine = sine * inv_length;
        motion->cosine = cosine * inv_length;
    } else {
        float sine;
        float cosine;

        inv_length = 1.0f / sqrtf(length_sq);
        motion->axis.x = inv_length * axis.x;
        motion->axis.y = inv_length * axis.y;
        motion->axis.z = inv_length * axis.z;

        angle = params->tangent_factor * sqrtf(dot(&tangent, &tangent)) / step;
        angle = (angle - 2.3561945f) + __builtin_fabsf(angle + 2.3561945f);
        angle = (angle + 4.712389f - __builtin_fabsf(4.712389f - angle)) * 0.25f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f) {
            sine = -sine;
        }
        motion->cosine = cosine;
        motion->sine = sine;
    }
}

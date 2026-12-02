/* USA LEVEL_01.REL:0x03E2C0. pinned links 1380 of 1388 bytes.
 * 275 differing words, first at +0x0. No matching credit.
 * Resolve the local angle-helper bindings and compare the final matrix copy schedule.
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
    char reserved_3c[0x2b8];
    Vec4 heading;
    Vec4 target;
    Vec4 velocity;
    float gain;
    float damping;
    float limit;
    char reserved_330[0x26c];
    Matrix *transform;
} Player;

extern float D_001EF29C;
extern float sqrtf(float);
extern float func_123A08(const Vec3 *, const Vec3 *, int);
extern void func_04D110(Player *, float);

static __inline__ void spring(float *position, float *velocity, float target,
                              float gain, float damping, float limit)
{
    int count = (int)(D_001EF29C * 59.998802f);
    int cap = 2;
    const int *steps = count < cap ? &count : &cap;
    int n = *steps;

    while (n > 0) {
        float speed = (target - *position) * gain - *velocity * damping;
        *velocity = speed;
        if (limit < speed) {
            *velocity = limit;
        } else if (speed < -limit) {
            *velocity = -limit;
        }
        --n;
        *position += *velocity;
    }
}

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

static __inline__ Vec3 cross(Vec3 a, Vec3 b)
{
    Vec3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
    return result;
}

void func_03E2C0(Player *player)
{
    Vec3 *heading = &player->heading.value;
    Vec3 *velocity = &player->velocity.value;
    const Vec3 *target = &player->target.value;
    float angle = __builtin_fabsf(func_123A08(heading, target, 1));
    Vec3 right;
    Vec3 up;
    Matrix *transform;

    if (angle < 3.1241393f) {
        spring(&heading->x, &velocity->x, target->x, player->gain, player->damping, player->limit);
        spring(&heading->y, &velocity->y, target->y, player->gain, player->damping, player->limit);
        spring(&heading->z, &velocity->z, target->z, player->gain, player->damping, player->limit);
    } else {
        func_04D110(player, angle);
    }

    normalize(heading);
    player->heading.w = 0.0f;
    right = cross(*heading, player->transform->z.value);
    normalize(&right);
    up = cross(right, *heading);

    transform = player->transform;
    transform->z.value = up;
    transform->x.value = right;
    transform->y.value = *heading;
    transform->x.w = 0.0f;
    transform->y.w = 0.0f;
    transform->z.w = 0.0f;
    transform->position.value = player->position;
    transform->position.w = 1.0f;
}

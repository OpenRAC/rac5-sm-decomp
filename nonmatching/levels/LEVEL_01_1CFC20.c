/* Retained reconstruction for LEVEL_01.REL [0x1CFC20, 0x1CFF28).
 *
 * The pinned SN link emitted 764 of 776 bytes. 193 words differ. First difference +0x0.
 *
 * Five GPR arguments including a signed low-byte seed in t0. Four ordered rand calls, with
 * optional sqrtf fallback and a degenerate-vector guard.
 *
 * Review cross-product operand aliasing and recover the signed-byte argument schedule before
 * retrying the measured float route.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x20];
    Vec3 local_up;
    unsigned char pad2c[0x19];
    unsigned char state;
    unsigned char pad46[0x2a];
    float intensity;
    unsigned char pad74[3];
    unsigned char timer;
} Object;

typedef struct {
    Vec3 velocity;
    float inv_duration;
    Vec3 lateral;
    float spin;
    signed char direction;
} Motion;

extern Vec3 D_00217E88;
extern int rand(void);
extern float sqrtf(float);

#define SET_LATERAL(up) \
    do { \
        motion->lateral.x = (up).y * direction->z - (up).z * direction->y; \
        motion->lateral.y = (up).z * direction->x - (up).x * direction->z; \
        motion->lateral.z = (up).x * direction->y - (up).y * direction->x; \
    } while (0)

void func_1CFC20(Object *obj, Motion *motion, const float *ranges,
                const Vec3 *direction, signed char spin_direction)
{
    float speed_min, speed_range, speed;
    float spin_min, spin_range;
    float duration_min, duration_range;
    float length_squared;

    obj->state = 0;
    obj->intensity = 1.0f;
    speed_min = ranges[0];
    speed_range = ranges[1] - speed_min;
    speed = speed_min + speed_range * ((float)rand() * 4.656612873077393e-10f);
    motion->velocity.x = speed * direction->x;
    motion->velocity.y = speed * direction->y;
    motion->velocity.z = speed * direction->z;

    if (direction->y < 0.95f)
        SET_LATERAL(D_00217E88);
    else
        SET_LATERAL(obj->local_up);

    length_squared = motion->lateral.x * motion->lateral.x +
                     motion->lateral.y * motion->lateral.y +
                     motion->lateral.z * motion->lateral.z;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inv_length = 1.0f / sqrtf(length_squared);
        motion->lateral.x *= inv_length;
        motion->lateral.y *= inv_length;
        motion->lateral.z *= inv_length;
    }

    spin_min = ranges[2];
    spin_range = ranges[3] - spin_min;
    motion->spin = spin_min + spin_range * ((float)rand() * 4.656612873077393e-10f);
    duration_min = ranges[4];
    duration_range = ranges[5] - duration_min;
    motion->inv_duration =
        1.0f / ((duration_min + duration_range * ((float)rand() * 4.656612873077393e-10f)) * 30.0f);

    if (spin_direction == -1)
        motion->direction = rand() % 2;
    else
        motion->direction = spin_direction;
    obj->timer = 0x20;
}

/* Retained reconstruction for LEVEL_01.REL [0x1CEFE0, 0x1CF268).
 *
 * The gnu-ee-trial-divpad SN link emitted 616 of 648 bytes. 151 words differ. First
 * difference +0x14.
 *
 * Four pointer arguments. The local ground-query status is consumed as a byte. The initial
 * speed is written before the negative-discriminant exit.
 *
 * Recover the initial vector stores and the signed root-selection branches. Qualify the
 * moved ground-query helper and height bias for all placements.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x20];
    Vec3 axis;
    unsigned char pad2c[4];
    Vec3 position;
} Frame;

typedef struct {
    unsigned char pad00[0x30];
    float height;
    float speed;
} Motion;

typedef struct {
    unsigned char pad00[0x34];
    float time;
    unsigned char pad38[4];
    float initial_speed;
    int kind;
} Event;

typedef struct {
    Vec3 normal;
    unsigned char flags;
    unsigned char pad0d[7];
    unsigned int found;
} GroundHit;

extern float D_0022F704;
extern int func_020570(float *, GroundHit *, const Vec3 *, unsigned int, unsigned int, float);
extern float sqrtf(float);

unsigned char func_1CEFE0(Event *event, const Frame *frame, const Vec3 *shift,
                          const Motion *motion)
{
    Vec3 position;
    GroundHit hit;
    float surface, height, initial, discriminant, delta, near_time, far_time;

    if (motion->speed <= 0.00001f)
        return 0;

    position.x = frame->position.x + shift->x;
    position.y = frame->position.y + shift->y;
    position.z = frame->position.z + shift->z;
    position.x += frame->axis.x * motion->speed;
    position.y += frame->axis.y * motion->speed;
    position.y += motion->height;
    position.z += frame->axis.z * motion->speed;
    if (!(unsigned char)func_020570(&surface, &hit, &position, 0x838, 0, position.y - D_0022F704) ||
        (hit.flags & 1))
        return 0;

    height = motion->height;
    if (!(surface <= height + height))
        return 0;

    initial = sqrtf((height + height) * 0.01111111231f);
    discriminant = (-initial) * (-initial) - (height - surface) * 0.02222222462f;
    event->initial_speed = initial;
    if (discriminant < 0.0f)
        return 0;

    delta = sqrtf(discriminant);
    near_time = (initial - delta) * 89.99999237f;
    far_time = (initial + delta) * 89.99999237f;
    if (far_time > 0.0f) {
        if (near_time > 0.0f) {
            float later = motion->speed / near_time;
            float earlier = motion->speed / far_time;
            if (__builtin_fabsf(event->time - earlier) < __builtin_fabsf(event->time - later))
                event->time = earlier;
            else
                event->time = later;
        } else {
            event->time = motion->speed / far_time;
        }
    } else {
        event->time = motion->speed / near_time;
    }

    event->kind = 4;
    return 1;
}

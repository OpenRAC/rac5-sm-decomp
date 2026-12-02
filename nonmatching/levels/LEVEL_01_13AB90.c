/*
 * USA LEVEL_01.REL 0x13AB90 through 0x13AE78 (exclusive).
 * Pinned -O2 -G0 isolated link: 704 of 744 bytes by size,
 * 183 differing words, first differing word at +0x0.
 * Recover the original placement of the common pursuit-response epilogue and
 * compare the 64-byte structure copy lowering.
 */
/* Chooses a pursuit response using the current target and distance thresholds. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    unsigned char unused[0x5c];
    unsigned int mode;
    unsigned char gap_60[0xc];
    Actor *target;
} State;

struct Actor {
    unsigned char unused[0x20];
    Vec3 forward;
    float forward_w;
    Vec3 position;
    unsigned char gap_3c[0x1c];
    State *state;
    unsigned char gap_5c[8];
    unsigned int flags;
};

typedef struct {
    float distance;
    float alignment;
    unsigned char response;
} Thresholds;

typedef struct {
    unsigned int before_scale[6];
    float scale;
    unsigned int after_scale[9];
} Pursuit;

extern int func_13A3A8(Actor *);
extern void func_13A5B0(Actor *, int, int);
extern const Thresholds *func_13D600(Actor *, State *);
extern void func_13BB80(Actor *, const Vec3 *, const Pursuit *);
extern const Pursuit D_0021B488, D_0021B4C8;
extern float sqrtf(float);

void func_13AB90(Actor *actor)
{
    State *state = actor->state;
    Actor *target = state->target;
    Vec3 direction;
    float distance;
    const Thresholds *thresholds;
    unsigned int mode;
    unsigned char response;

    if (!target || (target->flags & 0x40e)) {
        state->target = 0;
        response = func_13A3A8(actor);
    } else {
        direction.x = target->position.x - actor->position.x;
        direction.y = target->position.y - actor->position.y;
        direction.z = target->position.z - actor->position.z;
        distance = direction.x * direction.x + direction.y * direction.y +
                   direction.z * direction.z;
        if (distance < 2.384185791015625e-7f) {
            direction = actor->forward;
            distance = 0.0f;
        } else {
            float inverse;
            distance = sqrtf(distance);
            inverse = 1.0f / distance;
            direction.x *= inverse;
            direction.z *= inverse;
            direction.y *= inverse;
        }
        thresholds = func_13D600(actor, state);
        mode = state->mode;
        if ((mode < 2 || mode == 5 || mode == 6) && distance <= thresholds->distance &&
            thresholds->alignment <= direction.x * actor->forward.x +
                                      direction.y * actor->forward.y +
                                      direction.z * actor->forward.z) {
            response = thresholds->response;
        } else {
            if (4.0f <= distance) {
                func_13BB80(actor, &target->position, &D_0021B4C8);
            } else {
                Pursuit nearby = D_0021B488;
                nearby.scale = nearby.scale * distance * 0.25f;
                func_13BB80(actor, &target->position, &nearby);
            }
            return;
        }
    }
    func_13A5B0(actor, response, 0);
}

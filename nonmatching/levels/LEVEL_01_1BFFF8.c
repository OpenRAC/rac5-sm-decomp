/* USA LEVEL_01.REL:0x1BFFF8. 1052 of 1060 bytes, 200 differing words from +0x18 with gnu-ee-trial-divpad.
 * Verify the callback dispatcher and recover the translation register lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char reserved_00[0xC];
    Vec3 start;
    char reserved_18[8];
    Vec3 end;
} Beam;

typedef struct {
    char reserved_00[0xC];
    Vec3 position;
} Spark;

typedef struct {
    Beam *base;
    Beam *overlay;
    Spark *sparks[5];
} ShotResources;

typedef struct {
    char reserved_00[0x10];
    float distance;
    float speed;
} ShotState;

typedef struct {
    char reserved_00[0x20];
    Vec4 axis;
    Vec4 position;
    char reserved_40[0x14];
    ShotState *state;
    ShotResources *resources;
    char reserved_5c[8];
    unsigned int flags;
    char reserved_68[8];
    float elapsed;
} Actor;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_07C670(Actor *, int);
extern int func_1C04B0(Actor *, Vec3 *);
extern void func_0DC240(unsigned char, Vec4 *, Vec3 *, unsigned int, unsigned int,
                        unsigned char, unsigned char, int, float, float,
                        float, float, float, float);

static inline void Translate(Vec3 *point, const Vec3 *offset)
{
    point->x += offset->x;
    point->y += offset->y;
    point->z += offset->z;
}

void func_1BFFF8(Actor *actor, float delta)
{
    ShotState *state = actor->state;
    ShotResources *resources = actor->resources;
    Vec3 old_position, displacement, direction;
    Vec4 position;
    float step, angle, cosine, sine, radius;
    unsigned int i;
    int hit;

    if (!(actor->flags & 1))
        return;

    actor->elapsed += delta;
    if (actor->elapsed >= 5.0f) {
        func_07C670(actor, 1);
        return;
    }

    old_position.x = actor->position.xyz.x;
    old_position.y = actor->position.xyz.y;
    old_position.z = actor->position.xyz.z;
    step = state->speed * delta;
    displacement.x = step * actor->axis.xyz.x;
    displacement.y = step * actor->axis.xyz.y;
    displacement.z = step * actor->axis.xyz.z;
    Translate(&actor->position.xyz, &displacement);
    state->distance += state->speed * delta;
    Translate(&resources->base->start, &displacement);
    Translate(&resources->base->end, &displacement);
    Translate(&resources->overlay->start, &displacement);
    Translate(&resources->overlay->end, &displacement);
    for (i = 0; i < 5; ++i)
        Translate(&resources->sparks[i]->position, &displacement);

    hit = func_1C04B0(actor, &old_position);
    if (hit == -1)
        return;
    if (hit != 4) {
        for (i = 0; i < 5; ++i) {
            position = actor->position;
            direction.z = (float)rand() * 9.313225746154785e-10f - 1.0f;
            angle = (float)rand() * 2.925836239953128e-09f - 3.14159274f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radius = sqrtf(1.0f - direction.z * direction.z);
            direction.x = cosine * radius;
            direction.y = sine * radius;
            func_0DC240(0, &position, &direction, 0xFFFF0000u, 0x00FFFFFFu, 0,
                        3, 0, 0.10000000894f, 0.5f, 0.03f, 0.001f, 1.0f, 1.0f);
        }
    }
    func_07C670(actor, 1);
}

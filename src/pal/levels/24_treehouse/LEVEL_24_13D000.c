/* RAC5 role
 * Symbol: func_13D000
 * Name: Birdadactyl_update
 * Kind: inferred
 * Subsystem: Level scripts / Treehouse birds
 * Confidence: high
 * Behavior: Per-frame update of a bird. While the hero is 70 units away or
 *   more it only sets flag 0x20 and stops; closer, the flag is cleared. The
 *   goal then moves toward the current path point at a little more than the
 *   bird's speed, and within one unit it selects the next point, or the
 *   previous one when flying backward, wrapping at the ends of the path. The
 *   bird turns its forward axis toward the goal in the horizontal plane,
 *   rebuilds the right axis and moves forward by its speed.
 * Evidence: The class callback table names LEVEL_24 0x13D000 as Birdadactyl
 *   update. func_0189C8 returns the hero position, which is compared with a
 *   squared distance of 4900. The path holds 16-byte points at 0x04 and a
 *   point count at 0x14.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x13E2B0
 */

/* LEVEL_24.REL:0x13E2B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x10];
    float x;
    float z;
    float speed;
    Path *path;
    char pad20[4];
    int forward;
} Motion;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[5];
    unsigned char point;
    char pad46[0xE];
    Motion *motion;
    char pad58[0xC];
    int flags;
} Bird;

extern void func_0189C8(float *position);
extern float sqrtf(float x);

static __inline__ void Sub3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared3(Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale3(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float squared = LengthSquared3(v);

    if (!(squared < 2.384185791015625e-7f))
        Scale3(v, 1.0f / sqrtf(squared));
}

static __inline__ void Cross3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Add3(Vec4 *v, Vec4 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float Length2(Vec2 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y);
}

static __inline__ void Scale2(Vec2 *v, float s)
{
    v->x *= s;
    v->y *= s;
}

void func_13D000(Bird *bird, float dt)
{
    Motion *motion = bird->motion;
    Vec4 hero;
    Vec4 to_hero;
    Vec2 to_point;
    Vec4 aim;
    Vec4 move;
    float distance;

    func_0189C8(&hero.x);
    Sub3(&to_hero, &hero, &bird->pos);
    if (4900.0f <= LengthSquared3(&to_hero)) {
        if (!(bird->flags & 0x20))
            bird->flags |= 0x20;
        return;
    }
    if (bird->flags & 0x20)
        bird->flags &= ~0x20;
    to_point.x = motion->path->points[bird->point].x - motion->x;
    to_point.y = motion->path->points[bird->point].z - motion->z;
    distance = Length2(&to_point);
    if (distance <= 0.0001f)
        return;
    Scale2(&to_point, motion->speed * dt * (1.1f * STEP) / distance);
    motion->x += to_point.x;
    motion->z += to_point.y;
    if (distance <= 1.0f) {
        if (motion->forward) {
            bird->point++;
            if (bird->point == motion->path->count)
                bird->point = 0;
        } else {
            if (bird->point == 0)
                bird->point = motion->path->count - 1;
            else
                bird->point--;
        }
    }
    aim.x = motion->x - bird->pos.x;
    aim.y = 0.0f;
    aim.z = motion->z - bird->pos.z;
    aim.w = 0.0f;
    Copy4(&bird->forward, &aim);
    Normalize3(&bird->forward);
    Cross3(&bird->right, &bird->up, &bird->forward);
    Copy4(&move, &bird->forward);
    Scale3(&move, motion->speed * dt);
    Add3(&bird->pos, &move);
}

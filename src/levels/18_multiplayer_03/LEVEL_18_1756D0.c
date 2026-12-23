/* RAC5 role
 * Symbol: func_1756D0
 * Name: SentryTurretMPShot_CheckHit
 * Kind: descriptive
 * Subsystem: Multiplayer / Sentry turret
 * Confidence: high
 * Behavior: Tests whether a turret shot is finished. It first tests the
 *   piece of its path around its position against the objects of its target,
 *   then the nearest player within a small box and radius. A hit applies 12.5
 *   damage and returns 1. It also returns 1 when the time of the shot has
 *   reached its limit or 15, otherwise 0.
 * Evidence: The accepted update of SentryTurretMPShot shuts the shot down
 *   when this returns nonzero. func_148C80 returns the first object hit by a
 *   segment and func_111648 the nearest player; the damage goes through the
 *   hit callback of the class of the object.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1756D0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1756D0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

struct Shot;
struct Obj;

typedef struct Class {
    char pad_00[0x20];
    int (*hit)(struct Obj *obj, int a, int b, Vec3 *point, Vec4 *dir, struct Shot *shot, float damage);
} Class;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Class *cls;
    char pad_44[0x558];
    struct Obj *owner;
} Obj;

typedef struct State {
    int owner;
    int target;
    float time;
    float limit;
} State;

typedef struct Shot {
    char pad_00[0x20];
    Vec3 vel;
    char pad_2C[4];
    Vec3 pos;
    char pad_3C[0x18];
    State *state;
} Shot;

extern Obj *func_148C80(int a, int b, Vec4 *from, Vec4 *to);
extern Obj *func_111648(float *pos, float *outDist);
extern float fabsf(float x);

static __inline__ void Sub3(Vec4 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *d, const Vec3 *a, const Vec3 *v, float k)
{
    d->x = a->x + v->x * k;
    d->y = a->y + v->y * k;
    d->z = a->z + v->z * k;
}

int func_1756D0(Shot *shot)
{
    Vec4 seg[2];
    State *state;
    Obj *obj;
    Obj *near;

    state = shot->state;
    if (state->owner == 0)
        return 0;
    if (state->target != 0) {
        AddScaled(&seg[0], &shot->pos, &shot->vel, -0.5f);
        AddScaled(&seg[1], &shot->pos, &shot->vel, 0.5f);
        if ((obj = func_148C80(state->target, state->owner, &seg[0], &seg[1])) != 0) {
            obj->cls->hit(obj, 1, 1, &shot->pos, 0, shot, 12.5f);
            return 1;
        }
    }
    near = func_111648(&shot->pos.x, 0);
    if (near != 0) {
        Sub3(&seg[0], &near->pos, &shot->pos);
        seg[0].w = 0.0f;
        seg[1].x = seg[0].x;
        seg[1].y = seg[0].y + 0.55f;
        seg[1].z = seg[0].z;
        seg[1].w = seg[0].w;
        if (fabsf(seg[1].y) < 0.6f && seg[0].x * seg[0].x + seg[0].z * seg[0].z < 0.4f) {
            near->owner->cls->hit(near->owner, 1, 1, &shot->pos, &seg[0], shot, 12.5f);
            return 1;
        }
    }
    if (state->time >= state->limit)
        return 1;
    if (state->time >= 15.0f)
        return 1;
    return 0;
}

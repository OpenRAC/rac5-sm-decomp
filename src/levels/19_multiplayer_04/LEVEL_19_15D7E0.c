/* RAC5 role
 * Symbol: func_15D7E0
 * Name: UpdateFollowerSpawner
 * Kind: descriptive
 * Subsystem: Moby / Squad path
 * Confidence: medium
 * Behavior: Steps a four-state machine once per frame with the given time
 *   step. In state 0 it looks for one of eleven follower slots whose object is
 *   missing or in state 5 and whose start point lies between the current path
 *   point and the next one, remembers that slot and enters state 1; phase 2
 *   leads to state 2, and when the timer runs out the slot's object is
 *   started, stored as active and state 3 waits again before returning to
 *   state 0. It then chooses the mode of the object from its target: mode 0
 *   when the target is gone, flagged or more than 8 units away, or a newly
 *   selected one when there is no target and the game value is above 5.
 * Evidence: The path record in the configuration holds points of 16 bytes
 *   and a count at +0x14; the two dot products use only the horizontal plane.
 *   func_15EA78 receives the object and the new state, func_159DA0 the slot's
 *   object, func_15ECE8 the object and the result of func_15EC38. The meaning
 *   of D_001E07A0 and of the two tested flag bits is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15D7E0; one complete USA placement
 */

/* LEVEL_19.REL:0x15D7E0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x14 - 8];
    unsigned short count;
} Path;

typedef struct {
    Vec4 position;
    char pad10[0x30];
} Follower;

typedef struct Object Object;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Brain;

typedef struct {
    Path *path;
    Object *slots[11];
} Config;

typedef struct {
    Object *active[11];
    char pad2C[0x5C - 0x2C];
    Follower followers[11];
    char pad31C[0x378 - 0x31C];
    Object *target;
    char pad37C[0x389 - 0x37C];
    unsigned char point;
    unsigned char chosen;
    char pad38B[0x3B4 - 0x38B];
    float time;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47[0x54 - 0x47];
    Config *config;
    State *data;
    char pad5C[0x70 - 0x5C];
    float timer;
    char pad74[0x59C - 0x74];
    Brain *brain;
};

extern float D_001E07A0;
extern float sqrtf(float x);
extern void func_15EA78(Object *o, unsigned char state);
extern void func_159DA0(Object *o);
extern void func_15ECE8(Object *o, int mode);
extern int func_15EC38(Object *o);
extern void func_15DC98(Object *o, float dt);

static __inline__ void Sub(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Normalize(Vec4 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return 0.0f;

    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ int IsWaiting(const Object *o)
{
    return (unsigned int)(o->state - 2) < 2;
}

void func_15D7E0(Object *o, float dt)
{
    State *data = o->data;
    Config *config = o->config;
    Vec4 offset;
    Vec4 segment;
    Vec4 next;
    int i;

    data->time += dt;
    switch (o->state) {
    case 0:
        for (i = 0; i < 11; i++) {
            if (config->slots[i] != 0 && (data->active[i] == 0 || data->active[i]->state == 5)) {
                int before;
                int after;

                Sub(&offset, &data->followers[i].position, &config->path->points[data->point]);
                offset.y = 0.0f;
                before = data->point - 1;
                if (before < 0)
                    before = config->path->count - 1;
                Sub(&segment, &config->path->points[data->point], &config->path->points[before]);
                segment.y = 0.0f;
                if (Dot(&offset, &segment) > 0.0f) {
                    after = data->point + 1;
                    if (after >= config->path->count)
                        after = 0;
                    Sub(&next, &data->followers[i].position, &config->path->points[after]);
                    next.y = 0.0f;
                    Sub(&segment, &config->path->points[after], &config->path->points[data->point]);
                    segment.y = 0.0f;
                    if (Dot(&next, &segment) <= 0.0f) {
                        data->chosen = i;
                        func_15EA78(o, 1);
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        if (o->phase == 2)
            func_15EA78(o, 2);
        break;
    case 2:
        o->timer -= dt;
        if (o->timer <= 0.0f) {
            func_159DA0(config->slots[data->chosen]);
            data->active[data->chosen] = config->slots[data->chosen];
            func_15EA78(o, 3);
        }
        break;
    case 3:
        o->timer -= dt;
        if (o->timer <= 0.0f)
            func_15EA78(o, 0);
        break;
    }
    if (data->target != 0) {
        if (IsWaiting(o) || data->target->brain == 0 || (data->target->brain->flags & 6)) {
            func_15ECE8(o, 0);
        } else {
            Sub(&offset, &data->target->position, &o->position);
            offset.y = 0.0f;
            if (Normalize(&offset) > 8.0f)
                func_15ECE8(o, 0);
        }
    } else if (!IsWaiting(o)) {
        if (D_001E07A0 > 5.0f)
            func_15ECE8(o, func_15EC38(o));
    }
    func_15DC98(o, dt);
}

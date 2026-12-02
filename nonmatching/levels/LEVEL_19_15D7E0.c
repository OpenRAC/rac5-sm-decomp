/* USA LEVEL_19:0x15D7E0. Advances the route-trigger state machine and
 * updates the nearby target effect before the per-frame follow-up.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Point;
typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0xc];
    unsigned short count;
} Path;

typedef struct Obj Obj;
typedef struct {
    Path *path;
    Obj *spawns[11];
} Config;
typedef struct {
    Vec3 position;
    char pad0c[0x34];
} Trigger;
typedef struct {
    Obj *spawned[11];
    char pad2c[0x30];
    Trigger triggers[11];
    char pad31c[0x5c];
    Obj *effect_target;
    char pad37c[0xd];
    unsigned char waypoint, selected;
    char pad38b[0x29];
    int elapsed;
} State;
struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[9];
    unsigned char mode, flags46;
    char pad47[0xd];
    Config *config;
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float timer;
    char pad74[0x528];
    Obj *handle;
};

extern float D_001E07A0;
extern void func_159DA0(char *);
extern void func_15EA78(Obj *, unsigned int);
extern Obj *func_15EC38(Obj *);
extern void func_15ECE8(Obj *, int);
extern void func_15DC98(Obj *, float);

static __inline__ float After(const Vec3 *p, const Vec3 *from, const Vec3 *to)
{
    return ((p->x - to->x) * (to->x - from->x) + 0.0f)
           + (p->z - to->z) * (to->z - from->z);
}

void func_15D7E0(char *object, float step)
{
    Obj *obj = (Obj *)object;
    State *state = obj->state;
    Config *cfg = obj->config;
    Obj *target;

    state->elapsed = (int)((float)state->elapsed + step);
    switch (obj->mode) {
    case 0: {
        int i;
        for (i = 0; i < 11; ++i) {
            if (cfg->spawns[i] && (!state->spawned[i] || state->spawned[i]->mode == 5)) {
                Path *path = cfg->path;
                int current = state->waypoint;
                int previous = current - 1;
                int next = current + 1;
                Vec3 *position = &state->triggers[i].position;
                if (previous < 0)
                    previous = path->count - 1;
                if (0.0f < After(position, &path->points[previous].xyz,
                                 &path->points[current].xyz)) {
                    if (next >= path->count)
                        next = 0;
                    if (After(position, &path->points[current].xyz, &path->points[next].xyz) <= 0.0f) {
                        state->selected = i;
                        func_15EA78(obj, 1);
                        break;
                    }
                }
            }
        }
        break;
    }
    case 1:
        if (obj->flags46 == 2)
            func_15EA78(obj, 2);
        break;
    case 2:
        obj->timer -= step;
        if (!(0.0f < obj->timer)) {
            func_159DA0((char *)cfg->spawns[state->selected]);
            state->spawned[state->selected] = cfg->spawns[state->selected];
            func_15EA78(obj, 3);
        }
        break;
    case 3:
        obj->timer -= step;
        if (obj->timer <= 0.0f)
            func_15EA78(obj, 0);
        break;
    }

    target = state->effect_target;
    if (target) {
        if ((unsigned int)(obj->mode - 2) >= 2 && target->handle &&
                (target->handle->flags & 6u) == 0) {
            float x = target->position.x - obj->position.x;
            float z = target->position.z - obj->position.z;
            float distance2 = x * x + 0.0f + z * z;
            float distance = 0.0f;
            if (!(distance2 < 2.3841858e-7f))
                distance = __builtin_sqrtf(distance2);
            if (distance <= 8.0f)
                goto update;
        }
        func_15ECE8(obj, 0);
    } else if ((unsigned int)(obj->mode - 2) >= 2 && 5.0f < D_001E07A0) {
        func_15ECE8(obj, (int)func_15EC38(obj));
    }
update:
    func_15DC98(obj, step);
}

/* Local comparison with gnu-ee-trial.
 * LEVEL_19 916/1204 bytes, 297 differing words, first at +0x0.
 * Reopening condition
 * Compare the complete mode dispatch, including route-wrap guards and per-
 * case commoning, before revisiting FP scheduling.
 */

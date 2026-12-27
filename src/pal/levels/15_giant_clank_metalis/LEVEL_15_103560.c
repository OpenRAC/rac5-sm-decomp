/* RAC5 role
 * Symbol: func_103560
 * Name: UpdateLineMoveState
 * Kind: inferred
 * Subsystem: Giant Clank actors / State update
 * Confidence: medium
 * Behavior: Update method of one state. It turns the forward vector of the
 *   object toward its target direction, rebuilds its axes and advances the
 *   move timer. While the timer stays below one it places the object along a
 *   line with a trapezoidal speed curve and passes the displacement to the
 *   attached follower. At the end it queues a callback and enters state 2.
 * Evidence: func_0E5BB8 smooths the direction, func_0EB9C8 rebuilds the axes
 *   and func_0FCE88 with func_0FD100 queues func_0FD140 with a preset of the
 *   configuration. D_0016FB00 holds the state table with its enter and leave
 *   callbacks. The class of the object and the meaning of state 2 are not
 *   established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x104798
 */

/* LEVEL_15.REL:0x104798 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 forward;
    Vec3 up;
} Axes;

typedef struct {
    int unk_00;
    void (*step)(Obj *obj);
    void (*enter)(Obj *obj);
    void (*leave)(Obj *obj);
    char pad_10[0x0C];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    char pad_00[0x6C];
    float time_step;
    float ramp;
    char preset[4];
} Config;

typedef struct {
    char pad_00[0x1C];
    int follower;
} Attachment;

struct Slot {
    int handler;
    float time;
    float delay;
    char pad_0C[0x4C];
};

struct Queue {
    struct Slot slots[3];
    unsigned int head;
    unsigned int count;
};

struct Obj {
    int unk_000;
    int state;
    float time;
    Attachment *attachment;
    char pad_010[0x40];
    Vec3 direction;
    float distance;
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
    char pad_090[0x64];
    struct Queue queue;
    char pad_204[0x0C];
    Vec3 start;
    Vec3 target_forward;
    char pad_228[0x10];
    float turn_rate;
    Config *config;
};

extern StateSet D_0016FB00;
extern float D_002ECF08;
extern char D_002ECBA8[];
extern Axes D_002F3D98;

extern void func_1008E8(char *obj, void *target);
extern void func_0E5BB8(Vec3 *current, float *rate, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern char *func_0FCE88(struct Queue *queue, int handler, float delay);
extern void func_0FD100(char *handle, char *preset);
extern void func_0FD140(void *out, void *entry, float weight);
extern void func_0EB788(void *out, void *matrix, Vec3 *offset, int unused);

static __inline__ void CopyVector(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Orient(Obj *obj, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&obj->right, &obj->up, forward, up, &obj->right);
    CopyVector(&obj->forward, forward);
}

static __inline__ void Sub3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *dst, Vec3 *base, Vec3 *dir, float scale)
{
    dst->x = base->x + dir->x * scale;
    dst->y = base->y + dir->y * scale;
    dst->z = base->z + dir->z * scale;
}

static __inline__ void SetState(Obj *obj, int state)
{
    State *current = D_0016FB00.states + obj->state;

    if (current->leave != 0) {
        current->leave(obj);
    }
    obj->state = state;
    if (D_0016FB00.states[state].enter != 0) {
        D_0016FB00.states[state].enter(obj);
    }
}

static __inline__ float TrapezoidCurve(float time, float ramp)
{
    float end = 1.0f - ramp;

    if (time < ramp) {
        return time * 0.5f * time / (ramp * end);
    }
    if (time > end) {
        float rest = 1.0f - time;

        return 1.0f - rest * 0.5f * rest / (ramp * end);
    }
    return (time - ramp * 0.5f) / end;
}

void func_103560(Obj *obj)
{
    Axes *world = &D_002F3D98;
    Config *config = obj->config;
    float time;

    func_1008E8((char *)obj, D_002ECBA8);
    func_0E5BB8(&obj->forward, &obj->turn_rate, &obj->target_forward, (0.3333333432674408f * STEP), D_002ECF08);
    Orient(obj, &obj->forward, &world->up);
    time = obj->time + config->time_step;
    if (time >= 1.0f) {
        func_0FD100(func_0FCE88(&obj->queue, (int)func_0FD140, (0.05128205195069313f * 30.0f / 25.0f)), config->preset);
        SetState(obj, 2);
    } else {
        Vec3 old;
        Vec3 moved;
        float scale;

        obj->time = time;
        scale = obj->distance * TrapezoidCurve(time, config->ramp);
        old = obj->pos;
        AddScaled3(&obj->pos, &obj->start, &obj->direction, scale);
        Sub3(&moved, &obj->pos, &old);
        func_0EB788(&obj->attachment->follower, &obj->right, &moved, 0);
    }
}

/* RAC5 role
 * Symbol: func_10B8F8
 * Name: EasedMoveState_Update
 * Kind: descriptive
 * Subsystem: Giant Clank / Object states
 * Confidence: medium
 * Behavior: Advances a normalised time by a stored step. While it is below 1
 *   the position is the start point plus the offset scaled by an accelerating
 *   then easing curve; a second time value derived from it, once it is not
 *   negative, queues the callback func_0FD0E0 a single time and sets the fade
 *   value to one minus a smooth ramp. When the time reaches 1 the object is
 *   put at the end point, the leave hook of its state is called, the state
 *   becomes 2 and the enter hook of state 2 is called.
 * Evidence: D_0016FF50 is the state table walked by the accepted per-state
 *   callback runner of the same module (28-byte entries with callbacks), and
 *   func_0FCE88 adds an entry to the three-slot ring inside the object. The
 *   object class and the use of the fade value are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10B8F8, LEVEL_21.REL + 0x10B8F8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10B8F8 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    float time_step;
    float peak;
    float ease;
    float duration;
    Vec3 offset;
    unsigned char queued;
    char pad_029[0x03];
    float fade_base;
    float fade_rate;
    char pad_034[0x90];
    Vec3 pos;
    char pad_0D0[0x04];
    struct Queue queue;
    Vec3 start;
    char pad_1F0[0xB8];
    float fade;
};

extern StateSet D_0016FF50;
extern char *func_0FCE88(struct Queue *queue, int handler, float delay);
extern void func_0FD0E0(void *out, void *entry, float weight);

static __inline__ void Add3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void AddScaled3(Vec3 *dst, Vec3 *base, Vec3 *dir, float scale)
{
    dst->x = base->x + dir->x * scale;
    dst->y = base->y + dir->y * scale;
    dst->z = base->z + dir->z * scale;
}

static __inline__ void SetState(Obj *obj, int state)
{
    State *current = D_0016FF50.states + obj->state;

    if (current->leave != 0) {
        current->leave(obj);
    }
    obj->state = state;
    if (D_0016FF50.states[state].enter != 0) {
        D_0016FF50.states[state].enter(obj);
    }
}

static __inline__ float MoveCurve(float time, float duration, float peak, float ease)
{
    float elapsed = time * duration;

    if (peak * duration <= duration - elapsed) {
        return elapsed + elapsed;
    }
    return 1.0f - (1.0f - time) * ease * (duration - elapsed);
}

static __inline__ float EaseInOut(float time)
{
    if (time < 0.5f) {
        return (time + time) * time;
    } else {
        float rest = 1.0f - time;

        return 1.0f - (rest + rest) * rest;
    }
}

void func_10B8F8(Obj *obj)
{
    float time;
    float fade_time;

    time = obj->time + obj->time_step;
    if (time >= 1.0f) {
        Add3(&obj->pos, &obj->start, &obj->offset);
        SetState(obj, 2);
    } else {
        obj->time = time;
        AddScaled3(&obj->pos, &obj->start, &obj->offset,
                   MoveCurve(time, obj->duration, obj->peak, obj->ease));
        fade_time = time * obj->fade_rate + obj->fade_base;
        if (fade_time >= 0.0f) {
            if (obj->queued == 0) {
                obj->queued = 1;
                func_0FCE88(&obj->queue, (int)func_0FD0E0, 0.095238097f);
            }
            obj->fade = 1.0f - EaseInOut(fade_time);
        }
    }
}

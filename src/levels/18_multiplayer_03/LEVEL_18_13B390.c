/* RAC5 role
 * Symbol: func_13B390
 * Name: UpdateCrossbowGun
 * Kind: descriptive
 * Subsystem: Weapons / Crossbow
 * Confidence: high
 * Behavior: Per-frame update of the multiplayer crossbow. While the owner
 *   aims it moves the zoom with the stick or the buttons, keeps it between 0.1
 *   and the maximum and starts or stops the zoom sound; it also counts down
 *   the shot delay and ends the reload action. When the trigger is pressed and
 *   a shot is allowed it finds the aimed object and creates a bolt whose kind
 *   depends on the zoom.
 * Evidence: The method is the update callback of the class CrossbowGun.
 *   func_01F1E8 traces the aim line, func_13BC18 creates the bolt from
 *   D_001BEC00, func_072BC8 and func_072D30 start and stop the sound, and
 *   func_13B940 ends the shot. What the flag bit 1 of the state means is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x13B390; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x13B390 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct { u8 value; } Flag;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x14];
    u32 buttons;
    char pad18[0x28 - 0x18];
    float stick;
} Pad;

typedef struct {
    char pad000[0xC0];
    Pad pad;
    char pad0EC[0xF8 - 0xEC];
    int slot;
    char pad0FC[0x59C - 0xFC];
    void *model;
    char pad5A0[0x960 - 0x5A0];
    u64 abilities;
} Owner;

typedef struct {
    char pad00[0x3C];
    int level;
} Item;

typedef struct Voice Voice;

typedef struct {
    Owner *owner;
    int action;
    float zoom;
    float zoom_max;
    char pad10[0x38 - 0x10];
    Voice *voice;
    u32 flags;
} State;

typedef struct {
    char pad00[0x3F];
    u8 group;
} ClassInfo;

typedef struct {
    Matrix matrix;
    ClassInfo *cls;
    char pad44[1];
    u8 busy;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[0x70 - 0x5C];
    float delay;
} Object;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    Object *object;
    int kind;
} Hit;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct { int values[4]; } Bolt;

typedef struct {
    char pad00[0x24];
    int layout;
} Controls;

extern Controls *D_001A2F34;
extern Sound *D_001BEC40;
extern Bolt D_001BEC00[];
extern Vec4 D_001D4078;
extern float D_001D4098[];

extern float fabsf(float);
extern float func_13B330(Owner *);
extern void func_05C4A0(Owner *, int);
extern Item *func_021710(int, int);
extern int func_05C148(Owner *);
extern Matrix *func_035D20(Owner *);
extern void func_036608(Owner *);
extern float func_001040(void);
extern void func_072BC8(Object *, int, Voice **, int, int, int, u8, int, float, float, float, float);
extern void func_072D30(Voice *);
extern void func_05C498(Owner *, float);
extern int func_06F218(Object *, int);
extern void func_06F370(Object *, u32, float, int, int, float);
extern void func_103040(Vec4 *, Matrix *, Vec4 *);
extern int func_01F1E8(float *, Hit *, const Vec3 *, const Vec3 *, int, int, void *, float);
extern int func_020C88(Owner *);
extern void func_011F40(const Vec3 *, float, float, float, float, float);
extern Object *func_13BC18(Owner *, Vec4 *, Vec4 *, Bolt *, Object *, int, int, int, int, float);
extern void func_13B940(Object *);

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline void StartVoice(Object *object, State *state)
{
    Sound *sound = D_001BEC40;

    if (sound && state->voice == 0)
        func_072BC8(object, (int)sound, &state->voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

static inline void StopVoice(State *state)
{
    if (state->voice) {
        func_072D30(state->voice);
        state->voice = 0;
    }
}

static inline int GetObject(const Hit *hit, Object **out)
{
    if (hit->kind == 2) {
        *out = hit->object;
        return 1;
    }
    return 0;
}

static inline void Clear(float *value)
{
    *value = 0.0f;
}

void func_13B390(Object *object)
{
    State *state = object->state;
    Owner *owner = state->owner;
    Pad *pad = &owner->pad;
    Item *item;
    int ready;
    Vec4 position;
    Vec4 direction;
    Hit hit;
    float distance;
    Object *target;
    int found;

    func_05C4A0(owner, (int)func_13B330);
    item = func_021710(9, owner->slot);
    ready = func_05C148(owner);
    func_035D20(owner);
    func_036608(owner);
    if (ready) {
        int single;

        state->flags |= 2;
        if (IsZero(state->zoom)) {
            state->zoom_max = func_001040();
            state->zoom = func_001040();
        }
        single = D_001A2F34->layout == 2;
        if (pad->stick > 0.5f || (!single && (pad->buttons & 0x800))) {
            state->zoom -= 0.01f;
            if (state->zoom < 0.1f) {
                state->zoom = 0.1f;
                StopVoice(state);
            } else {
                StartVoice(object, state);
            }
        } else if (pad->stick < -0.5f || (!single && (pad->buttons & 0x200))) {
            state->zoom += 0.01f;
            if (state->zoom > state->zoom_max) {
                state->zoom = state->zoom_max;
                StopVoice(state);
            } else {
                StartVoice(object, state);
            }
        } else {
            StopVoice(state);
        }
        func_05C498(owner, state->zoom);
    } else if (state->zoom != 0.0f) {
        state->zoom = 0.0f;
    }

    if (object->delay != 0.0f) {
        object->delay -= 1.0f;
        if (object->delay < 0.0f)
            object->delay = 0.0f;
    }
    if (state->action == 3 && func_06F218(object, 0)) {
        object->busy = 0;
        state->action = 0;
        func_06F370(object, 0, 0.1f, 0, 1, 0.0f);
    }

    if (object->delay == 0.0f && func_020C88(owner) && (owner->abilities & 0x2000000000UL) && object->busy == 0) {
        if (D_001A2F34->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) {
            float range = state->zoom_max - 0.1f;
            float share = (state->zoom_max - state->zoom) / range;
            u32 level;
            Object *bolt;

            level = (int)(share * 3.0f);
            if (!ready)
                level = 0;
            func_011F40((Vec3 *)&object->matrix.position, 25.0f, 144.0f, 0.0f, (float)level * 5.0f, (float)level * 5.0f);
            target = 0;
            func_103040(&position, &object->matrix, &D_001D4078);
            direction = func_035D20(owner)->forward;
            Clear(&distance);
            found = func_01F1E8(&distance, &hit, (Vec3 *)&position, (Vec3 *)&direction, 0x28, 0, owner->model, D_001D4098[item->level]);
            if (found)
                GetObject(&hit, &target);
            bolt = func_13BC18(state->owner, &position, &direction, &D_001BEC00[level], target, item->level, ready, found, 0, distance);
            if (bolt) {
                bolt->state->owner = owner;
                func_13B940(object);
            }
        }
    }
}

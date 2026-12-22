/* RAC5 role
 * Symbol: func_156A08
 * Name: UpdateCrossbowGun
 * Kind: descriptive
 * Subsystem: Weapons / Crossbow
 * Confidence: high
 * Behavior: Updates the crossbow each frame. While the player aims it raises
 *   or lowers the zoom value inside its limits, with a zoom sound, and gives
 *   the value to the player. It counts down the shot delay, resets the reload
 *   action, casts a ray along the aim direction and marks the player when an
 *   object of group 1 is hit. When ammunition, ability, delay and trigger
 *   allow it, it shakes the camera with a strength that grows with the zoom,
 *   creates a bolt and starts the shot.
 * Evidence: The class table names this function CrossbowGun::update.
 *   func_0235C0 returns the weapon record whose count at +0x40 is tested
 *   through func_022C60, func_07E070 and func_07E1D8 start and stop a
 *   positional sound, func_020E98 is the ray test and func_157078 consumes one
 *   use. The meaning of the bit tested in the 64-bit player field is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x156A08; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x156A08 */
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
    char pad968[0x9E8 - 0x968];
    u8 aiming;
    char pad9E9[3];
    Vec3 aim_position;
    Vec3 aim_direction;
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

extern Controls *D_001E332C;
extern Sound *D_001F6570;
extern Bolt D_001F6530[];
extern Vec4 D_0020DAE0;
extern float D_0020DB00[];

extern float fabsf(float);
extern float func_1569A8(Owner *);
extern void func_068AA8(Owner *, int);
extern Item *func_0235C0(int, int);
extern int func_0687E8(Owner *);
extern Matrix *func_0390A0(Owner *);
extern void func_039A00(Owner *);
extern float func_0013D8(void);
extern void func_07E070(Object *, int, Voice **, int, int, int, u8, int, float, float, float, float);
extern void func_07E1D8(Voice *);
extern void func_068AA0(Owner *, float);
extern int func_07A140(Object *, int);
extern void func_07A398(Object *, u32, float, int, int, float);
extern void func_121BA8(Vec4 *, Matrix *, Vec4 *);
extern int func_020E98(float *, Hit *, const Vec3 *, const Vec3 *, int, int, void *, float);
extern void func_068810(Owner *);
extern int func_022C60(Owner *);
extern void func_0124E8(const Vec3 *, float, float, float, float, float);
extern Object *func_157340(Owner *, Vec4 *, Vec4 *, Bolt *, Object *, int, int, int, int, float);
extern void func_157078(Object *);

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline void StartVoice(Object *object, State *state)
{
    Sound *sound = D_001F6570;

    if (sound && state->voice == 0)
        func_07E070(object, (int)sound, &state->voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

static inline void StopVoice(State *state)
{
    if (state->voice) {
        func_07E1D8(state->voice);
        state->voice = 0;
    }
}

static inline void Copy(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Scaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Add(Vec4 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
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

void func_156A08(Object *object)
{
    State *state = object->state;
    Owner *owner = state->owner;
    Pad *pad = &owner->pad;
    Item *item;
    int ready;
    Vec4 position;
    Vec4 direction;
    Vec3 offset;
    Hit hit;
    float distance;
    Object *target;
    int found;

    func_068AA8(owner, (int)func_1569A8);
    item = func_0235C0(9, owner->slot);
    ready = func_0687E8(owner);
    func_0390A0(owner);
    func_039A00(owner);
    if (ready) {
        int single;

        state->flags |= 2;
        if (IsZero(state->zoom)) {
            state->zoom_max = func_0013D8();
            state->zoom = func_0013D8();
        }
        single = D_001E332C->layout == 2;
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
        func_068AA0(owner, state->zoom);
    } else if (state->zoom != 0.0f) {
        state->zoom = 0.0f;
    }

    if (object->delay != 0.0f) {
        object->delay -= 1.0f;
        if (object->delay < 0.0f)
            object->delay = 0.0f;
    }
    if (state->action == 3 && func_07A140(object, 0)) {
        object->busy = 0;
        state->action = 0;
        func_07A398(object, 0, 0.1f, 0, 1, 0.0f);
    }

    direction = func_0390A0(owner)->forward;
    if (owner->aiming) {
        Copy(&position, &owner->aim_position);
        Scaled(&offset, &owner->aim_direction, 0.02f);
        Add(&position, &offset);
    } else {
        func_121BA8(&position, &object->matrix, &D_0020DAE0);
    }
    Clear(&distance);
    target = 0;
    found = func_020E98(&distance, &hit, (Vec3 *)&position, (Vec3 *)&direction, 0x28, 0, owner->model, D_0020DB00[item->level]);
    if (found && hit.kind == 2 && hit.object->cls->group == 1)
        func_068810(state->owner);

    if (object->delay == 0.0f && func_022C60(owner) && (owner->abilities & 0x2000000000UL) && object->busy == 0) {
        if (D_001E332C->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) {
            float range = state->zoom_max - 0.1f;
            float share = (state->zoom_max - state->zoom) / range;
            u32 level;
            Object *bolt;

            level = (int)(share * 3.0f);
            if (!ready)
                level = 0;
            func_0124E8((Vec3 *)&object->matrix.position, 25.0f, 144.0f, 0.0f, (float)level * 5.0f, (float)level * 5.0f);
            if (found)
                GetObject(&hit, &target);
            bolt = func_157340(state->owner, &position, &direction, &D_001F6530[level], target, item->level, ready, found, 0, distance);
            if (bolt) {
                bolt->state->owner = owner;
                func_157078(object);
            }
        }
    }
}

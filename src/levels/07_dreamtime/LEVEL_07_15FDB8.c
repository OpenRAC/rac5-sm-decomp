/* RAC5 role
 * Symbol: func_15FDB8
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
 *   func_024BF0 returns the weapon record whose count at +0x40 is tested
 *   through func_024128, func_082B38 and func_082CA0 start and stop a
 *   positional sound, func_022360 is the ray test and func_160428 consumes one
 *   use. The meaning of the bit tested in the 64-bit player field is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x15FDB8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x15FDB8 */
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

extern Controls *D_002082AC;
extern Sound *D_0021B820;
extern Bolt D_0021B7E0[];
extern Vec4 D_002342E0;
extern float D_00234300[];

extern float fabsf(float);
extern float func_15FD58(Owner *);
extern void func_06BB48(Owner *, int);
extern Item *func_024BF0(int, int);
extern int func_06B888(Owner *);
extern Matrix *func_03B940(Owner *);
extern void func_03C3B0(Owner *);
extern float func_0013D8(void);
extern void func_082B38(Object *, int, Voice **, int, int, int, u8, int, float, float, float, float);
extern void func_082CA0(Voice *);
extern void func_06BB40(Owner *, float);
extern int func_07EC38(Object *, int);
extern void func_07EE90(Object *, u32, float, int, int, float);
extern void func_129108(Vec4 *, Matrix *, Vec4 *);
extern int func_022360(float *, Hit *, const Vec3 *, const Vec3 *, int, int, void *, float);
extern void func_06B8B0(Owner *);
extern int func_024128(Owner *);
extern void func_0124E8(const Vec3 *, float, float, float, float, float);
extern Object *func_1606F0(Owner *, Vec4 *, Vec4 *, Bolt *, Object *, int, int, int, int, float);
extern void func_160428(Object *);

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline void StartVoice(Object *object, State *state)
{
    Sound *sound = D_0021B820;

    if (sound && state->voice == 0)
        func_082B38(object, (int)sound, &state->voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

static inline void StopVoice(State *state)
{
    if (state->voice) {
        func_082CA0(state->voice);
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

void func_15FDB8(Object *object)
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

    func_06BB48(owner, (int)func_15FD58);
    item = func_024BF0(9, owner->slot);
    ready = func_06B888(owner);
    func_03B940(owner);
    func_03C3B0(owner);
    if (ready) {
        int single;

        state->flags |= 2;
        if (IsZero(state->zoom)) {
            state->zoom_max = func_0013D8();
            state->zoom = func_0013D8();
        }
        single = D_002082AC->layout == 2;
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
        func_06BB40(owner, state->zoom);
    } else if (state->zoom != 0.0f) {
        state->zoom = 0.0f;
    }

    if (object->delay != 0.0f) {
        object->delay -= 1.0f;
        if (object->delay < 0.0f)
            object->delay = 0.0f;
    }
    if (state->action == 3 && func_07EC38(object, 0)) {
        object->busy = 0;
        state->action = 0;
        func_07EE90(object, 0, 0.1f, 0, 1, 0.0f);
    }

    direction = func_03B940(owner)->forward;
    if (owner->aiming) {
        Copy(&position, &owner->aim_position);
        Scaled(&offset, &owner->aim_direction, 0.02f);
        Add(&position, &offset);
    } else {
        func_129108(&position, &object->matrix, &D_002342E0);
    }
    Clear(&distance);
    target = 0;
    found = func_022360(&distance, &hit, (Vec3 *)&position, (Vec3 *)&direction, 0x28, 0, owner->model, D_00234300[item->level]);
    if (found && hit.kind == 2 && hit.object->cls->group == 1)
        func_06B8B0(state->owner);

    if (object->delay == 0.0f && func_024128(owner) && (owner->abilities & 0x2000000000UL) && object->busy == 0) {
        if (D_002082AC->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) {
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
            bolt = func_1606F0(state->owner, &position, &direction, &D_0021B7E0[level], target, item->level, ready, found, 0, distance);
            if (bolt) {
                bolt->state->owner = owner;
                func_160428(object);
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_1699E8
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
 *   func_0242A8 returns the weapon record whose count at +0x40 is tested
 *   through func_023948, func_083E30 and func_083F98 start and stop a
 *   positional sound, func_021B80 is the ray test and func_16A058 consumes one
 *   use. The meaning of the bit tested in the 64-bit player field is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1699E8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1699E8 */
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

extern Controls *D_0020D12C;
extern Sound *D_00220C70;
extern Bolt D_00220C30[];
extern Vec4 D_00238E10;
extern float D_00238E30[];

extern float fabsf(float);
extern float func_169988(Owner *);
extern void func_06C8A8(Owner *, int);
extern Item *func_0242A8(int, int);
extern int func_06C5E8(Owner *);
extern Matrix *func_03CEA0(Owner *);
extern void func_03D800(Owner *);
extern float func_0011E0(void);
extern void func_083E30(Object *, int, Voice **, int, int, int, u8, int, float, float, float, float);
extern void func_083F98(Voice *);
extern void func_06C8A0(Owner *, float);
extern int func_07FF30(Object *, int);
extern void func_080188(Object *, u32, float, int, int, float);
extern void func_1322E0(Vec4 *, Matrix *, Vec4 *);
extern int func_021B80(float *, Hit *, const Vec3 *, const Vec3 *, int, int, void *, float);
extern void func_06C610(Owner *);
extern int func_023948(Owner *);
extern void func_012300(const Vec3 *, float, float, float, float, float);
extern Object *func_16A320(Owner *, Vec4 *, Vec4 *, Bolt *, Object *, int, int, int, int, float);
extern void func_16A058(Object *);

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline void StartVoice(Object *object, State *state)
{
    Sound *sound = D_00220C70;

    if (sound && state->voice == 0)
        func_083E30(object, (int)sound, &state->voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

static inline void StopVoice(State *state)
{
    if (state->voice) {
        func_083F98(state->voice);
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

void func_1699E8(Object *object)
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

    func_06C8A8(owner, (int)func_169988);
    item = func_0242A8(9, owner->slot);
    ready = func_06C5E8(owner);
    func_03CEA0(owner);
    func_03D800(owner);
    if (ready) {
        int single;

        state->flags |= 2;
        if (IsZero(state->zoom)) {
            state->zoom_max = func_0011E0();
            state->zoom = func_0011E0();
        }
        single = D_0020D12C->layout == 2;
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
        func_06C8A0(owner, state->zoom);
    } else if (state->zoom != 0.0f) {
        state->zoom = 0.0f;
    }

    if (object->delay != 0.0f) {
        object->delay -= 1.0f;
        if (object->delay < 0.0f)
            object->delay = 0.0f;
    }
    if (state->action == 3 && func_07FF30(object, 0)) {
        object->busy = 0;
        state->action = 0;
        func_080188(object, 0, 0.1f, 0, 1, 0.0f);
    }

    direction = func_03CEA0(owner)->forward;
    if (owner->aiming) {
        Copy(&position, &owner->aim_position);
        Scaled(&offset, &owner->aim_direction, 0.02f);
        Add(&position, &offset);
    } else {
        func_1322E0(&position, &object->matrix, &D_00238E10);
    }
    Clear(&distance);
    target = 0;
    found = func_021B80(&distance, &hit, (Vec3 *)&position, (Vec3 *)&direction, 0x28, 0, owner->model, D_00238E30[item->level]);
    if (found && hit.kind == 2 && hit.object->cls->group == 1)
        func_06C610(state->owner);

    if (object->delay == 0.0f && func_023948(owner) && (owner->abilities & 0x2000000000UL) && object->busy == 0) {
        if (D_0020D12C->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) {
            float range = state->zoom_max - 0.1f;
            float share = (state->zoom_max - state->zoom) / range;
            u32 level;
            Object *bolt;

            level = (int)(share * 3.0f);
            if (!ready)
                level = 0;
            func_012300((Vec3 *)&object->matrix.position, 25.0f, 144.0f, 0.0f, (float)level * 5.0f, (float)level * 5.0f);
            if (found)
                GetObject(&hit, &target);
            bolt = func_16A320(state->owner, &position, &direction, &D_00220C30[level], target, item->level, ready, found, 0, distance);
            if (bolt) {
                bolt->state->owner = owner;
                func_16A058(object);
            }
        }
    }
}

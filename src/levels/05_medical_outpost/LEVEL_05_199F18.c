/* RAC5 role
 * Symbol: func_199F18
 * Name: UpdateQuarkDoctor
 * Kind: descriptive
 * Subsystem: Enemies / Quark stage
 * Confidence: high
 * Behavior: Frame update of the doctor enemy of the Quark stage. State 0
 *   starts it hidden or at once, state 2 waits until the player enters its
 *   area, states 3 and 4 fade it in and out. In state 5 it turns to the player
 *   and plays a cycle of attack animations with a pause after every third one,
 *   in state 6 it strikes within four units and damages a player in front of
 *   it, and in state 7 it walks to a chosen point and slows by a spring. State
 *   8 picks the next attack state and state 9 fades the object out and removes
 *   it or returns its slot to the owner.
 * Evidence: The class table names this code QuarkDoctor::update. func_19AB60
 *   is its accepted state change, func_19B138 tests the area, func_075DD8 runs
 *   the color flash, func_013708 and func_013768 turn the object, and
 *   func_019A48 applies the damage from the table D_00208D00 for the current
 *   level. func_162870 informs the owner about the freed slot. D_001DE61C is
 *   the frame time. The meaning of the byte at 0x3A, set when the second
 *   attack phase starts, is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x199F18; one complete USA placement
 */

/* LEVEL_05.REL:0x199F18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[0xC];
    int field0C;
    int field10;
    int field14;
    char pad18[0x1C];
} Resource;

typedef struct {
    char pad00[4];
    Resource *resources;
    char pad08[0x37];
    unsigned char solid;
} Model;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Item;

typedef struct {
    char pad00[0x64];
    Item *items;
} Pool;

typedef struct {
    float step;
    float time;
    float angle;
    unsigned char phase;
} FlashState;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringConfig;

typedef struct {
    float values[8];
    float levels[8][4][4];
} Tuning;

typedef struct Volume Volume;
typedef struct Moby Moby;

typedef struct {
    void *area;
    void *emitter;
    Moby *owner;
    char pad0C[4];
    float delay;
    Volume *trigger;
    unsigned char instant;
} Vars;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    char pad04[4];
    float turn;
    float turn_rate;
    Vec3 target;
    char pad1C[4];
    float speed_rate;
    float lifetime;
    FlashState flash;
    unsigned char slot;
    unsigned char attacks;
    unsigned char hit;
} Data;

struct Moby {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Vars *vars;
    Data *data;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct {
    Moby *object;
    unsigned char mode;
    float extra;
} FlashTarget;

typedef struct Flash Flash;

extern float D_001DE61C;
extern Flash D_001F7BC8;
extern Tuning D_00208D00;
extern int D_002096F0;
extern const SpringConfig D_00212DF8;
extern const SpringConfig D_00212E08;
extern Pool D_0021B3F8[];

extern float sqrtf(float x);
extern int func_019A28(Volume *volume);
extern void func_018BF8(Moby *moby);
extern void func_07FE28(Moby *moby);
extern void func_19AB60(Moby *moby, int state);
extern int func_19B138(Moby *moby);
extern void func_075DD8(FlashTarget *target, Flash *flash, FlashState *state);
extern void *func_0198F0(void);
extern float func_013708(Moby *moby, float *turn, float *rate, const SpringConfig *config);
extern float func_013768(Moby *moby, float *turn, float *rate, const Vec3 *target, const SpringConfig *config);
extern int func_07A140(Moby *moby, int next);
extern void func_07A398(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern float func_07A118(Moby *moby);
extern float func_025C08(void);
extern int func_014AE8(Moby *moby, float height, float distance, float threshold);
extern int func_0270A8(void);
extern int func_019A48(int a, int b, const Vec3 *position, const Vec3 *direction, Moby *moby, float damage, float height);
extern void func_162870(Moby *owner, unsigned int slot);
extern void func_079CF8(Moby *moby, int notify);

static inline unsigned int GetFlags(Moby *moby)
{
    Resource *resource = &moby->model->resources[moby->resource];
    unsigned int base = moby->flags & 0x1420;
    unsigned int other = base | 1;
    unsigned int flags = base | 0x81;

    if (resource->field0C == 0)
        flags = other;
    if (resource->field10 != 0)
        flags |= 0x100;
    if (resource->field14 != 0)
        flags |= 0x200;
    if (moby->model->solid == 1)
        flags |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void SetItemFlags(Data *data, unsigned int flags)
{
    if (data->handle != 0xFFFF) {
        Item *item = &D_0021B3F8[data->pool].items[data->handle];

        item->flags = flags;
    }
}

static inline int UpdateFlash(Moby *moby, FlashState *state, int mode)
{
    FlashTarget target;

    target.mode = mode;
    target.object = moby;
    target.extra = 2.0f;
    func_075DD8(&target, &D_001F7BC8, state);
    return state->phase == 3;
}

static inline float GetFlatDistanceSquared(const Vec3 *to, const Vec3 *from)
{
    float x = to->x - from->x;
    float z = to->z - from->z;

    return x * x + z * z;
}

static inline float SetLength(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static inline float DirectionTo(Vec2 *out, const Vec3 *to, const Vec3 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
    return SetLength(out, 1.0f);
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void StepSpring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE61C * 59.998802f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void TurnTo(Moby *moby, float *turn, float *rate, const Vec3 *target)
{
    func_013768(moby, turn, rate, target, &D_00212DF8);
}

static inline void AddScaled(Vec3 *out, const Vec2 *v, float k)
{
    out->x += v->x * k;
    out->z += v->z * k;
}

static inline float GetDamage(int column)
{
    return D_00208D00.levels[D_002096F0 - 1][func_0270A8()][column];
}

void func_199F18(Moby *moby)
{
    Vars *vars = moby->vars;
    Data *data = moby->data;

    data->lifetime -= 0.033333335f;
    if (vars->trigger != 0 && func_019A28(vars->trigger)) {
        vars->trigger = 0;
        func_018BF8(moby);
    }
    switch (moby->state) {
    case 0:
        func_07FE28(moby);
        if (vars->instant) {
            func_19AB60(moby, 3);
            moby->flags |= 0x30;
        } else {
            func_19AB60(moby, 2);
        }
        break;
    case 1:
        break;
    case 2:
        if (func_19B138(moby)) {
            moby->flags &= ~0x20;
            func_19AB60(moby, 3);
        }
        break;
    case 3:
        if (moby->phase == 0) {
            if (UpdateFlash(moby, &data->flash, 0)) {
                moby->phase = 1;
                moby->flags &= ~0x8000000;
                moby->timer = 0.0f;
            }
        } else {
            moby->timer += 0.033333335f;
            if (moby->timer > vars->delay) {
                moby->flags &= ~0x400;
                func_19AB60(moby, 5);
                SetItemFlags(data, GetFlags(moby) | 0x1010);
            }
        }
        break;
    case 4:
        if (UpdateFlash(moby, &data->flash, 1)) {
            moby->flags &= ~0x8000000;
            func_19AB60(moby, 2);
            SetItemFlags(data, GetFlags(moby) | 0x1010);
        }
        break;
    case 5:
        if (moby->phase < 1 || moby->phase > 3) {
            if (!func_19B138(moby)) {
                func_19AB60(moby, 4);
                break;
            }
            if (GetFlatDistanceSquared(func_0198F0(), &moby->position) <= 16.0f) {
                func_19AB60(moby, 6);
                break;
            }
        }
        if (moby->phase == 0) {
            func_013708(moby, &data->turn, &data->turn_rate, &D_00212DF8);
            if (func_07A140(moby, 0)) {
                func_07A398(moby, 4, 0.125f, 0, 1, 0.0f);
                moby->phase = 1;
            }
        } else if (moby->phase == 1) {
            if (func_07A118(moby) >= 0.18333334f) {
                data->hit = 1;
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            if (func_07A140(moby, 0)) {
                func_07A398(moby, 5, 0.125f, 0, 1, 0.0f);
                moby->phase = 3;
            }
        } else if (moby->phase == 3) {
            if (func_07A140(moby, 0)) {
                data->attacks++;
                if (data->attacks >= 3) {
                    data->attacks = 0;
                    func_07A398(moby, 0, 0.125f, 0, 1, 0.0f);
                    moby->timer = 0.0f;
                    moby->phase = 4;
                } else {
                    func_07A398(moby, 3, 0.125f, 0, 1, 0.0f);
                    moby->phase = 0;
                }
            }
        } else if (moby->phase == 4) {
            func_013708(moby, &data->turn, &data->turn_rate, &D_00212DF8);
            moby->timer += 0.033333335f;
            if (moby->timer >= func_025C08() * 2.0f) {
                func_07A398(moby, 3, 0.125f, 0, 1, 0.0f);
                moby->phase = 0;
            }
        }
        break;
    case 6: {
        float time;

        func_013708(moby, &data->turn, &data->turn_rate, &D_00212DF8);
        if (GetFlatDistanceSquared(func_0198F0(), &moby->position) > 16.0f) {
            func_19AB60(moby, 5);
            break;
        }
        time = func_07A118(moby);
        if (time >= 0.5f && time <= 0.6666667f) {
            if (func_014AE8(moby, 2.0f, 20.25f, 0.85f)) {
                float damage = GetDamage(2);

                func_019A48(2, 2, &moby->position, &moby->forward, moby, damage, 1.5f);
            }
        }
        if (func_07A140(moby, 1)) {
            if (vars->emitter)
                func_19AB60(moby, 7);
            else
                func_19AB60(moby, 5);
        }
        break;
    }
    case 7: {
        Vec2 toward;

        if (!func_19B138(moby)) {
            func_19AB60(moby, 4);
            break;
        }
        StepSpring(&moby->timer, &data->speed_rate, 0.20000002f, D_00212E08.stiffness, D_00212E08.damping, D_00212E08.limit);
        TurnTo(moby, &data->turn, &data->turn_rate, &data->target);
        if (DirectionTo(&toward, &data->target, &moby->position) <= 0.1f)
            func_19AB60(moby, 5);
        AddScaled(&moby->position, &toward, moby->timer);
        break;
    }
    case 8:
        if (!func_19B138(moby)) {
            func_19AB60(moby, 4);
            break;
        }
        if (func_07A140(moby, 0)) {
            if (GetFlatDistanceSquared(func_0198F0(), &moby->position) <= 16.0f)
                func_19AB60(moby, 6);
            else
                func_19AB60(moby, 5);
        }
        break;
    case 9:
        if (moby->phase == 0) {
            if (func_07A140(moby, 0)) {
                func_07A398(moby, 9, 0.125f, 0, 1, 0.0f);
                moby->timer = 0.0f;
                moby->color = 0xFFFFFFFF;
                moby->flags |= 0x8000000;
                moby->phase = 1;
            }
        } else if (moby->phase == 1) {
            moby->timer += 0.033333335f;
            if (moby->timer > 1.0f)
                moby->timer = 1.0f;
            moby->color = (moby->color & 0xFFFFFF) | (((int)(moby->timer * -255.0f) + 255) << 24);
            if (moby->timer == 1.0f) {
                if (vars->owner) {
                    func_162870(vars->owner, data->slot);
                    func_07FE28(moby);
                } else {
                    func_079CF8(moby, 1);
                }
            }
        }
        break;
    }
}

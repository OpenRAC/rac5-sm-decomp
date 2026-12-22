/* RAC5 role
 * Symbol: func_1B10F8
 * Name: UpdateBossDash
 * Kind: descriptive
 * Subsystem: Moby / Dayni Moon boss
 * Confidence: medium
 * Behavior: Updates the dash attack of the boss. It keeps the camera on the
 *   boss and works in three phases. First it lets the boss take off, shows its
 *   seven parts and waits until it faces the player and its timer has run out.
 *   Then it flies forward at a sprung speed and height until the player lies
 *   behind it and it is more than 13 units away from the arena centre. Last it
 *   brakes, turns around, stores its angle and distance from the centre,
 *   clears the springs and picks the next attack. It also refreshes its
 *   collision proxy and hurts the player when he touches its body box.
 * Evidence: The spring, proxy and facing helpers are those of the sibling
 *   LEVEL_08_1B38D0, func_1B00D8 is the function that picks the next state and
 *   func_1B22A0 applies it. D_0026F558 is the circle centre used by
 *   LEVEL_08_1B38D0 and D_002843D0 the matrix of the player. The class entry
 *   0x75CAA72C is the one spawned by LEVEL_08_189710. The words dash and brake
 *   are inferred from the motion.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B10F8; one complete USA placement
 */

/* LEVEL_08.REL:0x1B10F8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Actor *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad018[0xF0];
    float dashSpeed;
    char pad10C[0xD0];
    Actor *parts[7];
    char pad1F8[0x1A8];
    void *voice;
    float side;
    float lean;
    float radius;
    float angle;
    float rise;
    float drift;
    float push;
    float speed;
    float strength;
    unsigned char animation;
    unsigned char pad3C9;
    unsigned char shown;
} State;

struct Actor {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    unsigned char phase;
    char pad47[0x11];
    State *state;
    char pad5C[0x14];
    float timer;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringTuning;

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    float step;
} Clock;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} ClassEntry;

typedef struct {
    char pad00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x18];
    Sound *appear;
} Sounds;

extern Clock D_00237E1C;
extern ClassTable *D_0024FC50[1];
extern const Vec3 D_0026F558;
extern float D_0026F778[];
extern float D_0026F788[];
extern SpringTuning D_0026F798;
extern SpringTuning D_0026F7A8;
extern float D_0026F7B8[];
extern Vec3 D_0026F7C0;
extern Vec3 D_0026F7D0;
extern Grid D_0027E978[];
extern Matrix D_002843D0;
extern Sounds D_003E7BA0;

extern float atan2f(float y, float x);
extern float sqrtf(float x);
extern float func_0013D8(void);
extern void func_003400(float a, float b);
extern void func_003A58(Vec4 *position, int flag, float a, float b);
extern void func_003C08(int value);
extern void func_003C58(void);
extern float func_013770(Actor *actor, float *a, float *b, float *tuning);
extern int func_0288B8(void);
extern int func_040D98(float damage, int element, int hit_class, const float *point, const Vec4 *direction, Actor *source);
extern int func_084A40(Actor *actor, int track);
extern void func_084C98(Actor *actor, unsigned int animation, float blend, int a, int b, float start);
extern Actor *func_0844E0(ClassEntry *entry, unsigned int key, Matrix *matrix, int flags);
extern void func_088940(Actor *actor, Sound *sound, void **handle, int a, int b, int c, int d, int e, float volume, float pitch, float near, float far);
extern int func_088BB8(void *argument, void (*callback)(void *), unsigned int key);
extern int func_089D30(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_09D490(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0BCE20(int owner, unsigned char flag, float value, float amount);
extern int func_12B7C0(Vec3 *point, Vec3 *center, Vec3 *half);
extern void func_137108(Vec3 *out, Matrix *matrix, Vec4 *point);
extern void func_137BB8(Matrix *out, Actor *in, int a);
extern int func_1B00D8(Actor *actor);
extern void func_1B22A0(Actor *actor, int mode, int next);
extern void func_1B32A0(void *argument) __asm__("D_001B32A0");

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_00237E1C.step * 59.998802185058594f);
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

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_09D490(&D_0027E978[grid], p, low, high, flags);
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static inline void SetCameraValues(float a, float b)
{
    func_003400(a, b);
}

static inline ClassEntry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50[0]->count; i++) {
        ClassEntry *entry = &D_0024FC50[0]->entries[i];

        if (entry->key == key)
            return entry;
    }
    return 0;
}

static inline Actor *Spawn(unsigned int key, Matrix *matrix)
{
    ClassEntry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, key, matrix, 0xFF);
}

static inline void Play(Actor *actor, Sound *sound, void **handle)
{
    if (sound != 0)
        func_088940(actor, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void ShowParts(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;

    if (!state->shown) {
        for (i = 0; i < 7; i++)
            state->parts[i] = Spawn(0x75CAA72C, 0);
        state->shown = 1;
        Play(actor, D_003E7BA0.appear, &state->voice);
    }
}

static inline void SpringTo(float *value, float *rate, float target, const SpringTuning *tuning)
{
    Spring(value, rate, target, tuning->stiffness, tuning->damping, tuning->limit);
}

static inline void Accelerate(State *state, float speed)
{
    SpringTo(&state->speed, &state->push, speed, &D_0026F7A8);
}

static inline void Advance(Vec4 *position, const Vec4 *direction, float distance)
{
    position->x += direction->x * distance;
    position->y += direction->y * distance;
    position->z += direction->z * distance;
}

static inline float SquaredFlatDistance(const Vec3 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline Vec4 *PositionOf(Matrix *matrix)
{
    return &matrix->position;
}

static inline void Toward(Vec2 *out, const Vec4 *to, const Vec4 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

static inline void Away(Vec2 *out, const Vec4 *from, const Vec3 *center)
{
    out->x = from->x - center->x;
    out->y = from->z - center->z;
}

static inline float FlatDot(const Vec2 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->z;
}

static inline void Scale(Vec2 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static inline float Normalize(Vec2 *v)
{
    float squared = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float root;
    Vec2 *unit = v;
    float length;

    if (squared < 2.384185791015625e-07f) {
        length = 0.0f;
    } else {
        root = sqrtf(squared);
        squared = one / root;
        Scale(unit, squared);
        length = root;
    }
    return length;
}

static inline void ToPolar(Vec2 *v, float *radius, float *angle)
{
    *radius = Normalize(v);
    *angle = atan2f(v->y, v->x);
}

static inline void EnterCircle(Actor *actor, Vec2 *offset)
{
    State *state = actor->state;

    ToPolar(offset, &state->radius, &state->angle);
}

static inline int Contains(const Vec3 *low, const Vec3 *high, Vec3 *point)
{
    Vec3 center;
    Vec3 half;

    center.x = (low->x + high->x) * 0.5f;
    center.y = (low->y + high->y) * 0.5f;
    center.z = (low->z + high->z) * 0.5f;
    half.x = high->x - center.x;
    half.y = high->y - center.y;
    half.z = high->z - center.z;
    return (unsigned char)func_12B7C0(point, &center, &half);
}

static inline void ResetSprings(Actor *actor)
{
    State *state = actor->state;

    state->side = 0.0f;
    state->lean = 0.0f;
    state->rise = 0.0f;
    state->push = 0.0f;
    state->speed = 0.0f;
    state->drift = 0.0f;
}

void func_1B10F8(Actor *actor)
{
    State *state = actor->state;

    func_0BCE20(0x662, 0x5A, 1.0f, state->strength);
    func_003A58(&actor->matrix.position, 0, 1.0f, -func_0013D8());
    SetCameraValues(0.0f, 0.0f);
    func_003C58();
    func_003C08(0);
    func_088BB8(actor, func_1B32A0, 1);
    {
        {
            if (actor->phase == 0) {
                float facing;

                actor->timer -= 1.0f;
                if (state->animation == 3 && func_084A40(actor, 0)) {
                    state->animation = 2;
                    func_084C98(actor, 2, 0.15f, 0, 1, 0.0f);
                    ShowParts(actor);
                }
                facing = func_013770(actor, &state->side, &state->lean, D_0026F778);
                if (state->animation == 2 && facing >= 0.99f && actor->timer <= 0.0f)
                    actor->phase = 1;
            } else if (actor->phase == 1) {
                Vec2 delta;

                SpringTo(&actor->matrix.position.y, &state->rise, D_0026F558.y + 2.5f, &D_0026F798);
                SpringTo(&state->speed, &state->push, state->dashSpeed, &D_0026F7A8);
                Advance(&actor->matrix.position, &actor->matrix.forward, state->speed);
                Toward(&delta, PositionOf(&D_002843D0), &actor->matrix.position);
                if (FlatDot(&delta, &actor->matrix.forward) <= 0.0f && SquaredFlatDistance(&D_0026F558, &actor->matrix.position) > 169.0f)
                    actor->phase = 2;
            } else {
                Accelerate(state, 0.0f);
                Advance(&actor->matrix.position, &actor->matrix.forward, state->speed);
                SpringTo(&actor->matrix.position.y, &state->rise, D_0026F558.y + 3.0f, &D_0026F798);
                if (func_013770(actor, &state->side, &state->lean, D_0026F788) >= 0.97f) {
                    Vec2 offset;
                    int next;

                    Away(&offset, &actor->matrix.position, &D_0026F558);
                    EnterCircle(actor, &offset);
                    ResetSprings(actor);
                    next = func_1B00D8(actor);
                    func_1B22A0(actor, actor->mode, next);
                }
            }
            UpdateProxy(&state->proxy, 0x1191);
        }
    }
    {
        {
            Vec3 point;
            Matrix inverse;

            func_137BB8(&inverse, actor, 0);
            func_137108(&point, &inverse, PositionOf(&D_002843D0));
            if (Contains(&D_0026F7C0, &D_0026F7D0, &point))
                func_040D98(D_0026F7B8[func_0288B8()], 9, 1, 0, &actor->matrix.forward, actor);
        }
    }
}

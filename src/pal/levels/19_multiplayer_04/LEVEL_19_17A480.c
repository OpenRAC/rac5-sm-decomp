/* RAC5 role
 * Symbol: func_17A480
 * Name: TorsoRocket_Update
 * Kind: descriptive
 * Subsystem: Weapons / Torso rocket
 * Confidence: high
 * Behavior: Moves the rocket one frame. The first call starts its looping
 *   sound, clears its timer, measures the distance to the surface ahead up to
 *   40 units and starts a launch effect. Later calls advance the timer, and
 *   when the trigger test fires every object within 2.0 units (1.5 in level 6)
 *   gets the strike callback of its class with a damage from a table row
 *   chosen by the level; the rocket then runs its miss handler if no callback
 *   returned 4 and is removed. Each frame it moves forward and narrows its
 *   flame along a smooth curve, and every other frame it emits smoke.
 * Evidence: The class callback table names this function
 *   TorsoRocket::update. func_17A988 is the proximity test, func_01A758
 *   returns the objects around a position, func_06F9A8 is the removal with a
 *   flag, and D_001CFEE0 is indexed by the level number minus 16. What the
 *   return value 4 of the strike callback means is inferred from its effect
 *   here.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x17B838
 */

/* LEVEL_19.REL:0x17B838 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
} Contact;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad_00[0x20];
    int (*strike)(Object *object, int kind, int count, Vec3 *position, Vec3 *offset, Object *source, float damage);
    unsigned int key;
} Class;

typedef struct {
    float height;
    char pad_04[4];
    float width;
    float phase;
    float rate;
    int beam;
    int voice;
} State;

struct Object {
    Vec3 up;
    char pad_0C[0x14];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Class *type;
    char pad_44;
    unsigned char state;
    char pad_46[0xE];
    State *data;
    char pad_58[0x18];
    float timer;
};

typedef struct {
    float values[8][8];
} Tuning;

extern unsigned int D_001A2C64;
extern Sound *D_001BF5D4;
extern Vec3 D_001CDF28;
extern Tuning D_001CFEE0;
extern int D_001D16A0;

extern int rand(void);
extern int func_01A758(Object **out, int max, Vec3 *position, int mask, int filter, int a, int b, float range);
extern int func_01E550(float *output, Contact *contact, Vec3 *origin, Vec3 *direction, float distance, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern float func_024500(void);
extern void func_06F9A8(Object *object, int unused);
extern void func_073660(Object *object, Sound *sound, int *voice, int loop, int a, int b, int priority, int c, float volume, float pitch, float near, float far);
extern void func_0CA140(int kind, Vec3 *position, Vec3 *direction, unsigned int color, unsigned int second_color, float width, float length, float life, float drag, float angle, Object *object, int mode, int texture);
extern void func_0CB038(int kind, Vec3 *position, unsigned int color, int a, int b, int c, unsigned int mask, float x, float y, float z);
extern void func_1262A8(void);
extern int func_17A988(Object *object);
extern void func_17AB08(Object *object);

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656613e-10f);
}

static inline float ShrinkingWidth(float t)
{
    if (t <= 0.0001f)
        return 0.75f;
    if (t >= 0.999f)
        return 0.3f;
    t = (t * t * -2.0f * t + t * t * 3.0f) * -0.45f + 0.75f;
    return t;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Measure(State *state, Object *object, float limit)
{
    Contact contact;
    float distance;

    if (func_01E550(&distance, &contact, &object->position, &object->forward, limit, 0x28, 0, 0))
        state->height = distance;
    else
        state->height = limit;
}

static inline float GetTuning(int column)
{
    return D_001CFEE0.values[D_001D16A0 - 16][column];
}

static inline void Strike(Object *object, Object *other, int *missed)
{
    Vec3 offset;

    Sub(&offset, &other->position, &object->position);
    if (other->type->strike) {
        float damage = GetTuning(2);

        if (other->type->key == 0xE1FB4893)
            damage = 2.0f;
        if (other->type->strike(other, 1, 1, &object->position, &offset, object, damage) == 4)
            *missed = 0;
    }
}

static inline void Move(Object *object, float speed)
{
    Vec3 step;

    Scale(&step, &object->forward, speed);
    Add(&object->position, &object->position, &step);
}

static inline void PlaySound(Object *object, Sound *sound, int *voice)
{
    if (sound)
        func_073660(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void EmitSmoke(Object *object, State *state)
{
    Vec3 start;
    Vec3 direction;
    float angle;

    Copy(&start, &D_001CDF28);
    start.z -= 0.3f;
    Copy(&direction, &D_001CDF28);
    direction.z = -1.0f;
    angle = RandomRange(0.0f, 0.2f);
    func_0CA140(3, &start, &direction, 0xFF204080, 0xFF204080, 0.05f, state->width, 0.25f, 0.015f, angle, object, 1, 9);
}

void func_17A480(Object *object)
{
    State *state = object->data;

    if (state->voice == 0)
        PlaySound(object, D_001BF5D4, &state->voice);
    if (object->state == 0) {
        object->timer = 0.0f;
        object->state = 1;
        state->phase = 0.0f;
        state->rate = 0.047999047f;
        func_0CB038(2, &object->position, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF, 1.0f, state->phase, (0.33333334f * STEP));
        ((void (*)(int beam, int keep, int set))func_1262A8)(state->beam, -1, 8);
        Measure(state, object, 40.0f);
        ((void (*)(int beam, int keep, int set))func_1262A8)(state->beam, -9, 0);
    } else if (object->state == 1) {
        object->timer += (0.5f * STEP);
        if (func_17A988(object)) {
            Object *list[32];
            unsigned int count;
            unsigned int i;
            int missed;
            float range;

            ((void (*)(int beam, int keep, int set))func_1262A8)(state->beam, -1, 8);
            range = D_001D16A0 == 6 ? 1.5f : 2.0f;
            count = func_01A758(list, 32, &object->position, 0x129, 0x101, 0xFFFF, 1, range);
            missed = 1;
            ((void (*)(int beam, int keep, int set))func_1262A8)(state->beam, -9, 0);
            for (i = 0; i < count; i++)
                Strike(object, list[i], &missed);
            if (missed)
                func_17AB08(object);
            func_06F9A8(object, 1);
        }
        Move(object, func_024500() * (0.5f * STEP));
        if (state->phase <= 1.0f) {
            state->phase += state->rate;
            state->width = ShrinkingWidth(state->phase);
        }
    }
    if (!(D_001A2C64 & 1))
        EmitSmoke(object, state);
}

/* RAC5 role
 * Symbol: func_18FE88
 * Name: UpdateRotorDoor
 * Kind: inferred
 * Subsystem: Level objects / Doors
 * Confidence: medium
 * Behavior: Updates a device with a rotor that moves another object. In mode
 *   1 the rotor spins up for 2.5 seconds, then two sounds start and mode 2
 *   begins with a running time of 2 or 4 seconds. In mode 2 the device blows
 *   particles while the time lasts and keeps the rotor turning. If the driven
 *   object lies in front of it, the device measures the free path, shakes the
 *   object for 1.5 seconds, then moves it along the path with growing speed
 *   while turning it, and finally lets the rotor run down. When there is no
 *   driven object, or it is not in front, the device stops its sound and
 *   returns to mode 0 at the end of the time.
 * Evidence: func_1907B0 reduces the rotor's turn rate and reports when it
 *   stands upright again. func_0200D0 is the mesh contact query that returns a
 *   distance and func_0E79C8 receives a particle burst with a position and two
 *   velocities. func_11D4D0 builds a rotation about an axis and func_11EAB8
 *   applies it to an object. The driven object is only known as the first
 *   pointer of the record; the word door is a guess.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x191320
 */

/* LEVEL_09.REL:0x191320 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct {
    float normal[3];
    unsigned int surface;
    const void *object;
    int hit_kind;
} Contact;

typedef struct {
    Vec3 position;
    float size_min;
    float size_max;
    float spread;
    Vec3 velocity_min;
    Vec3 velocity_max;
} Burst;

typedef struct {
    Vec3 side;
    float side_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
    char pad_40[5];
    unsigned char mode;
    unsigned char phase;
    char pad_47[0x1D];
    int flags;
    char pad_68[8];
    float time;
} Object;

typedef struct {
    Object *door;
    int field_04;
    Object *wheel;
    char pad_0C[4];
    unsigned char quick;
    unsigned char kind;
    unsigned char hide;
} Params;

typedef struct {
    float pending;
    float speed;
    float lift;
    float time_left;
    float moved;
    float distance;
    float spin;
    char *sound;
} State;

extern SoundPreset *D_001F279C;
extern SoundPreset *D_001F27A0;
extern int D_0037E980[1];

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern int func_0200D0(float length, float *distance, Contact *contact, const Vec3 *from, const Vec3 *direction, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_07D450(Object *object, SoundPreset *preset, char **handle, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);
extern void func_07D5B8(char *sound);
extern void func_0E79C8(int system, Burst *burst, int count, float first, float interval);
extern void func_11D4D0(float *rotation, Vec3 *axis, float angle);
extern void func_11EAB8(Object *out, Object *in, float *rotation);
extern int func_1907B0(char *object, char *wheel);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scaled(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ float Length2(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Length2(v);

    if (!(square < 2.3841858e-07f))
        Scale(v, 1.0f / Sqrt(square));
}

static __inline__ void SubFlat(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DotFlat(const Vec2 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->z;
}

static __inline__ void ScaleFlat(Vec2 *v, float k)
{
    v->x = k * v->x;
    v->y = k * v->y;
}

static __inline__ void NormalizeFlat(Vec2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 2.3841858e-07f)) {
        scale = one / Sqrt(scale);
        ScaleFlat(v, scale);
    }
}

static __inline__ float GetFacing(const Object *object, const Object *target)
{
    Vec2 flat;

    SubFlat(&flat, &target->position, &object->position);
    NormalizeFlat(&flat);
    return DotFlat(&flat, &object->forward);
}

static __inline__ void MeasurePath(float *distance, const Vec3 *from, const Vec3 *direction)
{
    Contact contact;
    Vec3 start;

    Copy(&start, from);
    start.y += 0.5f;
    func_0200D0(20.0f, distance, &contact, &start, direction, 0x69, 0, 0);
}

static __inline__ void ScaleLevel(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->z = k * in->z;
}

static __inline__ void Add(Vec3 *v, const Vec3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static __inline__ void PlayPreset(Object *object, SoundPreset *preset, char **handle)
{
    if (preset)
        func_07D450(object, preset, handle, 0, 0, 0, 0, 1,
                    preset->setting[0], preset->setting[1], preset->setting[2], preset->setting[3]);
}

static __inline__ void Turn(Object *object, Vec3 *axis, float angle)
{
    float rotation[12];

    func_11D4D0(rotation, axis, angle);
    func_11EAB8(object, object, rotation);
}

static __inline__ void Emit(int system, Burst *burst, float *pending, float rate, float interval, float least)
{
    float before = *pending;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > least) {
        func_0E79C8(system, burst, (int)whole, (1.0f - before) * interval, interval);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ int Chance(int limit, int count)
{
    return rand() % count <= limit;
}

static __inline__ void Slide(Object *object, Params *params, State *state, Object *door)
{
    Vec3 step;

    state->lift += -(0.005555556f * STEP * STEP);
    state->speed += 0.16f;
    ScaleLevel(&step, &object->forward, state->speed);
    step.y = object->up.y * state->lift;
    state->moved += state->speed;
    if (state->moved >= state->distance) {
        params->door = 0;
        object->phase = 3;
    } else {
        Add(&door->position, &step);
    }
}

void func_18FE88(Object *object, Params *params, State *state)
{
    Object *wheel = params->wheel;

    if (object->mode == 1) {
        int done = 0;

        if (wheel) {
            state->spin += (0.075f * STEP * STEP);
            if (state->spin > 0.9f)
                state->spin = 0.9f;
            Turn(wheel, &wheel->forward, state->spin);
            Normalize(&wheel->forward);
            object->time += (1.0f / 25.0f);
            if (object->time >= 2.5f)
                done = 1;
        } else {
            done = 1;
        }
        if (done) {
            PlayPreset(object, D_001F279C, 0);
            PlayPreset(object, D_001F27A0, &state->sound);
            state->pending = 0.0f;
            state->time_left = params->quick ? 2.0f : 4.0f;
            object->time = 0.0f;
            object->mode = 2;
            object->phase = 0;
        }
    } else if (object->mode == 2) {
        Object *door;

        state->time_left -= (1.0f / 25.0f);
        {
            float rotation[12];

            if (state->time_left >= 0.0f) {
                Burst burst;
                unsigned int i;

                Copy(&burst.position, &object->position);
                burst.position.y += 1.5f;
                for (i = 0; i < 1; i++) {
                    burst.size_min = burst.size_max = 0.75f;
                    Scaled(&burst.velocity_max, &object->forward, 10.0f);
                    Scaled(&burst.velocity_min, &object->forward, 8.0f);
                    burst.spread = 8.0f;
                    Emit(D_0037E980[0], &burst, &state->pending, 1.0f, 0.0f, 0.0f);
                }
            }
            if (wheel) {
                func_11D4D0(rotation, &wheel->forward, state->spin);
                func_11EAB8(wheel, wheel, rotation);
                Normalize(&wheel->forward);
            }
        }
        door = params->door;
        if (door == 0) {
            if (wheel && state->time_left <= 0.0f && func_1907B0((char *)object, (char *)wheel)) {
                if (state->sound)
                    func_07D5B8(state->sound);
                if (params->hide)
                    object->flags |= 0x410;
                object->mode = 0;
            }
        } else {
            float angle;

            if (GetFacing(object, door) <= 0.95f) {
                if (state->time_left < 0.0f) {
                    if (state->sound)
                        func_07D5B8(state->sound);
                    object->mode = 0;
                }
                return;
            }
            angle = 0.0f;
            if (object->phase == 0) {
                MeasurePath(&state->distance, &door->position, &object->forward);
                object->phase = 1;
                angle = -0.3f;
            }
            if (object->phase == 1) {
                angle = Chance(1, 10) ? 0.012f : -0.012f;
                object->time += (1.0f / 25.0f);
                if (object->time >= 1.5f) {
                    state->moved = 0.0f;
                    object->phase = 2;
                }
            } else if (object->phase == 2) {
                Slide(object, params, state, door);
                angle = -(0.050000004f * STEP);
            } else if (object->phase == 3) {
                if (wheel) {
                    if (func_1907B0((char *)object, (char *)wheel))
                        object->mode = 0;
                } else {
                    object->time += (1.0f / 25.0f);
                    if (object->time >= 1.5f)
                        object->mode = 0;
                }
                return;
            }
            Turn(door, &object->side, -angle);
        }
    }
}

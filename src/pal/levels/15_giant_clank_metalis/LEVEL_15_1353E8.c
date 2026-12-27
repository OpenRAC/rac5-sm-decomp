/* RAC5 role
 * Symbol: func_1353E8
 * Name: UpdateEngineExhaust
 * Kind: descriptive
 * Subsystem: Giant Clank / Engine effects
 * Confidence: medium
 * Behavior: Per-frame update of the engine effect of the giant character. In
 *   state 0 it takes fourteen mirrored nozzle points and directions through
 *   the current and the previous pose and emits the particles that are due; in
 *   state 1 it sets the plume height from the progress while the animation is
 *   in phase 3. Afterwards it moves the volume of two looping sounds toward
 *   the thrust, starts them when needed and stops them when they are almost
 *   silent, and sets the updated flag.
 * Evidence: func_124968 receives the emitter record with the particle count,
 *   func_12B2C0 and func_12B488 start and stop the voices 6 and 7 with their
 *   entries of D_0015D5C8, and func_1345E8 gives the phase. The object names
 *   are not in the data.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x136AE0
 */

/* LEVEL_15.REL:0x136AE0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Pose;

typedef struct {
    float yaw;
    float pitch;
} Angles;

typedef struct {
    float value;
} Phase;

typedef struct {
    Vec3 position;
    Vec3 previous;
    Vec3 direction;
    Vec3 previous_direction;
    void *config;
} Emitter;

typedef struct {
    char pad00[0x14];
    float volume;
    char pad18[0xC];
    Vec3 pos;
} Voice;

typedef struct {
    void *actor;
    char pad004[0x48];
    Voice *voice;
    char pad050[8];
    Voice *second_voice;
    char pad05C[0x40];
    Pose previous;
    Pose current;
    char pad0FC[0x60];
    unsigned char updated;
    char pad15D[3];
    int state;
    Phase phases[14];
    char pad19C[0x5C];
    float progress;
} Engine;

typedef struct {
    char pad00[0x14];
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad14[8];
    float fade_in;
    float fade_out;
    char pad24[4];
    float volume;
} SoundInfo;

extern Engine D_002F4F88;
extern Angles D_0015DFC0[];
extern char D_0015DFF8[];
extern Vec3 D_00171B80;
extern void *D_002A8B80;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];

extern float sqrtf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern void func_0EA938(Vec3 *out, Pose *pose, Vec3 *v);
extern void func_0EABF0(Vec3 *out, Pose *pose, Vec3 *v);
extern void func_124968(void *pool, Emitter *emitter, int count, float first, float step);
extern int func_1345E8(void);
extern void func_134718(float height);
extern void func_12B488(Voice **voice, int sound);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, Voice **voice, float inner_range, float outer_range, float volume, float pitch);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    *cosine = cosf(angle);
    *sine = Sqrt(1.0f - *cosine * *cosine);
    if (angle < 0.0f)
        *sine = -*sine;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Direction(Vec3 *out, float yaw, float pitch)
{
    float sin_yaw;
    float cos_yaw;
    float sin_pitch;
    float cos_pitch;

    SinCos(yaw, &sin_yaw, &cos_yaw);
    SinCos(pitch, &sin_pitch, &cos_pitch);
    Set(out, cos_pitch * sin_yaw, -sin_pitch, cos_pitch * cos_yaw);
}

static inline void Emit(void *pool, Phase *phase, Emitter *emitter, float rate, float step)
{
    float old = phase->value;
    float total = old + rate;
    float n = floorf(total);

    if (n > 0.0f) {
        func_124968(pool, emitter, (int)n, (1.0f - old) * step, step);
        phase->value = total - n;
    } else {
        phase->value = total;
    }
}

static inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static inline unsigned char IsEven(int i)
{
    return !(i & 1);
}

static inline float Approach(const float *current, float target, int sound)
{
    float value = *current;

    if (target < value) {
        float lowered = value - D_0015D5C8[sound].fade_out;
        float silence = 0.0f;

        value = *Max(&lowered, &silence);
    } else {
        float raised = value + D_0015D5C8[sound].fade_in;

        value = *Min(&raised, &target);
    }
    return value;
}

static inline void UpdateLoop(Voice **slot, Vec3 *pos, int sound, float thrust)
{
    Voice *voice = *slot;

    if (voice != 0) {
        float volume = Approach(&voice->volume, thrust * D_0015D5C8[sound].volume, sound);

        if (volume <= 0.015625f) {
            func_12B488(slot, sound);
        } else {
            voice->volume = volume;
            voice->pos = *pos;
        }
    } else if (thrust > 0.015625f) {
        SoundInfo *info = &D_0015D5C8[sound];
        float volume = thrust * info->volume;

        func_12B2C0(sound, &D_002F2FE0[sound], pos, slot, info->inner_range, info->outer_range, *Min(&info->fade_in, &volume), info->pitch);
    }
}

void func_1353E8(void)
{
    Engine *engine = &D_002F4F88;
    float thrust = 0.0f;

    switch (engine->state) {
    case 0: {
        Emitter emitter;
        void *pool = D_002A8B80;
        Pose *current = &engine->current;
        Pose *previous = &engine->previous;
        int i;

        emitter.config = D_0015DFF8;
        for (i = 0; i < 14; i++) {
            Vec3 direction;
            Vec3 nozzle;

            nozzle = D_00171B80;
            if (IsEven(i))
                nozzle.x = -nozzle.x;
            Direction(&direction, D_0015DFC0[i / 2].yaw, D_0015DFC0[i / 2].pitch);
            func_0EA938(&emitter.direction, current, &direction);
            func_0EA938(&emitter.previous_direction, previous, &direction);
            func_0EABF0(&emitter.position, current, &nozzle);
            func_0EABF0(&emitter.previous, previous, &nozzle);
            Emit(pool, &D_002F4F88.phases[i], &emitter, 0.0764f, (15.70680522918701f / STEP));
        }
        thrust = 1.0f;
        break;
    }
    case 1:
        if (func_1345E8() == 3) {
            float left = 1.0f - engine->progress;

            func_134718(left * left * left * -3.5f + 4.0f);
        }
        break;
    }
    UpdateLoop(&D_002F4F88.voice, &D_002F4F88.previous.pos, 6, thrust);
    UpdateLoop(&D_002F4F88.second_voice, &D_002F4F88.previous.pos, 7, thrust);
    D_002F4F88.updated = 1;
}

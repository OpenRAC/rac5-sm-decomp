/* RAC5 role
 * Symbol: func_188BD0
 * Name: UpdatePlatformGroup
 * Kind: descriptive
 * Subsystem: Medical Outpost / Moving platforms
 * Confidence: high
 * Behavior: Runs the phase machine of a group of six platforms. When the
 *   player is within nine units it plays a sound and spawns three sparks on
 *   their paths, fades them in, lets them fly to the platform and burn out,
 *   then moves the platforms backwards, places the two riders, fades the group
 *   color in and out and removes the parts, and finally carries the first
 *   platform along a path until its end. While the player stands on a moving
 *   platform the same movement is added to the carried offset of the player.
 *   The last phase puts the platform at its final position and removes
 *   everything.
 * Evidence: The class callback table names this slot Lvl05Platform::update.
 *   func_189DF0 and func_189B18 are the accepted steps of the three sparks,
 *   func_015198 the accepted path follower, func_079CF8 removes an object and
 *   func_07E070 plays an object sound. D_00220E40 is the player record; its
 *   word at 0x334 is compared with the platform. The purpose of func_018760
 *   (camera or view change) is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x188BD0; one complete USA placement
 */

/* LEVEL_05.REL:0x188BD0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct {
    char pad_00[0x14];
    float inner_range;
    float outer_range;
    float volume;
    float pitch;
} Sound;

struct Object;

typedef struct {
    char pad_00[0x28];
    void (*update_transform)(struct Object *object);
} ObjectMethods;

typedef struct {
    char pad_00[0x10];
    ObjectMethods *methods;
} ObjectClass;

typedef struct {
    int id;
    Vec3 *position;
} Path;

typedef struct {
    struct Object *platforms[6];
    struct Object *riders[2];
    int path;
    struct Object *speaker;
    Path *spark_paths[3];
    float speed_rate;
    int camera;
} Settings;

typedef struct {
    struct Object *sparks[3];
    Vec3 follower;
    char pad_18[0x1C];
    void *spark_sounds[3];
} State;

typedef struct Object {
    Matrix matrix;
    ObjectClass *type;
    char pad_44;
    unsigned char phase;
    unsigned char step;
    char pad_47[0xD];
    Settings *settings;
    State *state;
    char pad_5C[5];
    unsigned char draw_flags;
    char pad_62[2];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float time;
} Object;

typedef struct {
    char pad_00[0x24];
    unsigned int tag;
    char pad_28[0x1C];
} ClassEntry;

typedef struct {
    char pad_00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassTable;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad_000[0x334];
    Object *ground;
    char pad_338[0xAA4 - 0x338];
    Vec3 carried;
} Hero;

extern "C" {
extern struct {
    float value;
} D_001DE61C;
extern unsigned int D_001E3338;
extern ClassTable *D_001F5E10;
extern struct {
    unsigned int value;
} D_001F77FC;
extern struct {
    unsigned int value;
} D_001F7800;
extern struct {
    Sound *sound;
} D_001F7810;
extern struct {
    Sound *sound;
} D_001F7814;
extern struct {
    Sound *sound;
} D_001F7818;
extern SpringSettings D_001FABC8;
extern Matrix D_00206CC0;
extern Vec3 D_00206D88;
extern Vec3 D_002112E0;
extern Vec3 D_002112F0[3];
extern Hero D_00220E40;

extern float sqrtf(float x);
extern int func_015198(Vec3 *point, Vec3 *follower, int path, int index, int loop, float *progress, float step, float scale);
extern void func_018760(int camera, unsigned char mode, int force);
extern Vec3 *func_0198F0(void);
extern Object *func_079BE0(ClassEntry *entry, unsigned int tag, Matrix *matrix, int alpha);
extern void func_079CF8(Object *object, int notify);
extern void func_07E070(Object *object, Sound *sound, void **voice, int loop, int mode, int fixed, unsigned char priority, int follow, float inner_range, float outer_range, float volume, float pitch);
extern int func_189B18(Object *object);
extern int func_189DF0(Object *object);
extern void func_18A0E8(Object *spark, float intensity);
extern void func_19AAC0(Object *object);
}

extern void PlayPositionalSound(Sound *sound, const Vec3 *position, float delay, void **voice, unsigned int group)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyFrame(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
    out->right.w = 0.0f;
    out->up.w = 0.0f;
    out->forward.w = 0.0f;
    out->position.w = 1.0f;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, const SpringSettings *settings)
{
    float stiffness = settings->stiffness;
    float damping = settings->damping;
    float limit = settings->limit;
    int steps = (int)(D_001DE61C.value * 59.998802185058594f);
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

static inline void Advance(float *value, float step, float limit)
{
    *value += step;
    if (*value > limit)
        *value = limit;
}

static inline void SetAlpha(Object *object, int alpha)
{
    object->color = (object->color & 0xFFFFFF) | (alpha << 24);
}

static inline void Play(Object *object, Sound *sound, void **voice)
{
    if (sound)
        func_07E070(object, sound, voice, 0, 0, 0, 0, 1, sound->inner_range, sound->outer_range, sound->volume, sound->pitch);
}

static inline void UpdateTransform(Object *object)
{
    void (*update)(Object *object) = object->type->methods->update_transform;

    if (update)
        update(object);
}

static inline ClassEntry *FindClass(unsigned int tag)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->entries[i].tag == tag)
            return &D_001F5E10->entries[i];
    }
    return 0;
}

static inline Object *Spawn(unsigned int tag, Matrix *matrix, int alpha)
{
    ClassEntry *entry = FindClass(tag);

    if (entry == 0)
        return 0;
    return func_079BE0(entry, tag, matrix, alpha);
}

extern "C" void func_188BD0(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;

    if (object->phase == 0) {
        Vec3 origin;
        Vec3 *player;
        float dx;
        float dz;
        Matrix matrix;

        if (object->step == 0) {
            for (unsigned int i = 0; i < D_001F7800.value; i++) {
                if (settings->riders[i])
                    settings->riders[i]->flags |= 0x430;
            }
            object->step = 1;
        }
        Copy(&origin, (Vec3 *)&settings->platforms[0]->matrix.position);
        player = func_0198F0();
        dx = player->x - origin.x;
        dz = player->z - origin.z;
        if (dx * dx + dz * dz <= 81.0f) {
            {
                unsigned int group = D_001E3338;

                PlayPositionalSound(D_001F7818.sound, (Vec3 *)&settings->speaker->matrix.position, 0.0f, 0, group);
            }
            settings->speaker->draw_flags &= ~1;
            CopyFrame(&matrix, &D_00206CC0);
            for (unsigned int i = 0; i < 3; i++) {
                Object *spark;

                Copy((Vec3 *)&matrix.position, settings->spark_paths[i]->position);
                Subtract((Vec3 *)&matrix.forward, &D_002112F0[i], &origin);
                matrix.forward.y -= 6.0f;
                Normalize((Vec3 *)&matrix.forward);
                Cross((Vec3 *)&matrix.up, (Vec3 *)&matrix.forward, &D_00206D88);
                Normalize((Vec3 *)&matrix.up);
                Cross((Vec3 *)&matrix.right, (Vec3 *)&matrix.up, (Vec3 *)&matrix.forward);
                spark = Spawn(0xC11D90FF, &matrix, 255);
                if (spark) {
                    spark->color = 0xFFFFFF;
                    spark->flags |= 0x50;
                }
                state->sparks[i] = spark;
            }
            object->step = 0;
            object->time = 0.0f;
            object->phase = 1;
        }
    } else if (object->phase == 1) {
        if (object->step == 0) {
            unsigned int color;

            Advance(&object->time, 0.0333333350718021f, 1.0f);
            color = ((int)(object->time * 255.0f) << 24) | 0xFFFFFF;
            for (unsigned int i = 0; i < 3; i++) {
                if (state->sparks[i]) {
                    state->sparks[i]->color = color;
                    func_18A0E8(state->sparks[i], object->time);
                }
            }
            if (object->time >= 1.0f) {
                for (unsigned int i = 0; i < 3; i++) {
                    if (state->sparks[i])
                        Play(state->sparks[i], D_001F7810.sound, &state->spark_sounds[i]);
                }
                object->time = 0.0f;
                object->step = 1;
            }
        } else if (object->step == 1) {
            Spring(&object->time, &settings->speed_rate, 0.13333334028720856f, &D_001FABC8);
            if (func_189DF0(object)) {
                object->time = 0.0f;
                object->step = 2;
            }
        } else if (object->step == 2) {
            if (func_189B18(object)) {
                Play(object, D_001F7814.sound, 0);
                object->time = 0.0f;
                object->step = 3;
            }
        } else if (object->step == 3) {
            object->time += 0.01666666753590107f;
            if (object->time >= 2.5f) {
                object->phase = 2;
                object->step = 0;
                object->time = 0.0f;
            }
            for (unsigned int i = 0; i < D_001F77FC.value; i++) {
                Hero *hero = &D_00220E40;
                Object *platform = settings->platforms[i];
                Vec3 delta;

                Scale(&delta, (Vec3 *)&platform->matrix.forward, -0.01666666753590107f);
                if (hero->ground == platform)
                    Add(&hero->carried, &hero->carried, &delta);
                Add((Vec3 *)&platform->matrix.position, (Vec3 *)&platform->matrix.position, &delta);
                UpdateTransform(platform);
            }
        }
    } else if (object->phase == 2) {
        if (object->step == 0) {
            for (unsigned int i = 0; i < D_001F7800.value; i++) {
                Object *rider = settings->riders[i];

                if (rider) {
                    Object *platform = settings->platforms[i];

                    AddScaled((Vec3 *)&rider->matrix.position, (Vec3 *)&platform->matrix.position, (Vec3 *)&platform->matrix.forward, -5.0f);
                    rider->flags &= ~0x20;
                    rider->flags &= ~0x10;
                    rider->flags &= ~0x400;
                    UpdateTransform(rider);
                    func_19AAC0(rider);
                }
            }
            object->step = 1;
        } else if (object->step == 1) {
            Object *last = 0;

            for (unsigned int i = 0; i < D_001F7800.value; i++) {
                if (settings->riders[i]) {
                    last = settings->riders[i];
                    if ((last->flags & 9) != 1)
                        settings->riders[i] = 0;
                }
            }
            if (last == 0) {
                object->flags &= ~0x20;
                object->flags |= 0x40;
                object->color = 0xFFFFFF;
                object->step = 2;
            }
        } else if (object->step == 2) {
            Advance(&object->time, 0.0333333350718021f, 1.0f);
            SetAlpha(object, (int)(object->time * 255.0f));
            if (object->time >= 1.0f) {
                object->time = 0.0f;
                object->step = 3;
            }
        } else if (object->step == 3) {
            if (D_00220E40.ground == settings->platforms[0]) {
                for (unsigned int i = 1; i < D_001F77FC.value; i++)
                    settings->platforms[i]->flags |= 0x40;
                object->time = 0.0f;
                object->step = 4;
                Play(object, D_001F7818.sound, 0);
            }
        } else if (object->step == 4) {
            Advance(&object->time, 0.0333333350718021f, 1.0f);
            SetAlpha(object, (int)(object->time * -255.0f) + 255);
            for (unsigned int i = 1; i < D_001F77FC.value; i++)
                settings->platforms[i]->color = object->color;
            if (object->time >= 1.0f) {
                for (unsigned int i = 1; i < D_001F77FC.value; i++)
                    func_079CF8(settings->platforms[i], 1);
                object->flags |= 0x20;
                Copy(&state->follower, (Vec3 *)&settings->platforms[0]->matrix.position);
                object->phase = 3;
                func_018760(settings->camera, 5, 1);
            }
        }
    } else if (object->phase == 3) {
        Hero *hero = &D_00220E40;
        Object *platform = settings->platforms[0];
        Vec3 *position = (Vec3 *)&platform->matrix.position;
        Vec3 before;
        Vec3 delta;

        Copy(&before, position);
        if (func_015198(position, &state->follower, settings->path, (int)&object->step, 1, 0, 0.10000000894069672f, 1.2000000476837158f)) {
            func_079CF8(object, 1);
        } else {
            Subtract(&delta, position, &before);
            Add(&hero->carried, &hero->carried, &delta);
            UpdateTransform(platform);
        }
    } else if (object->phase == 4) {
        Object *platform = settings->platforms[0];

        Copy((Vec3 *)&platform->matrix.position, &D_002112E0);
        UpdateTransform(platform);
        for (unsigned int i = 0; i < D_001F77FC.value; i++) {
            if (i != 0)
                func_079CF8(settings->platforms[i], 1);
            if (i < D_001F7800.value) {
                if (settings->riders[i])
                    func_079CF8(settings->riders[i], 1);
            }
        }
        func_079CF8(object, 1);
    }
}

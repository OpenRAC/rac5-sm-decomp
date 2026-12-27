/* RAC5 role
 * Symbol: func_153598
 * Name: LevelMP02Water_update
 * Kind: descriptive
 * Subsystem: Level logic / Multiplayer water
 * Confidence: high
 * Behavior: Per-frame update of a water object. It scrolls two texture
 *   phases, registers a callback for the object, and tests whether the
 *   position returned by func_111D38 is inside its volume. Outside, it stops
 *   the water sound; inside, it starts the sound when needed and emits a
 *   continuous spray plus a splash every update and a mist particle on
 *   a separate counter from the matrix of its place. Returns nothing.
 * Evidence: The function is the update slot of the class LevelMP02Water;
 *   D_002D65E8 is a table with one matrix per place, D_001B1240, D_001B1244
 *   and D_001B1248 are effect handles and D_001B124C is the sound. func_073C48
 *   and func_073DB0 start and stop the sound. A second emission uses
 *   D_001C75A8 and D_001C75F0 when the latter is not zero; what distinguishes
 *   those places is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1548C8
 */

/* LEVEL_17.REL:0x1548C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct TriggerVolume TriggerVolume;
typedef struct Settings Settings;

typedef struct {
    int value;
} Handle;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    TriggerVolume *volume;
} Data;

typedef struct {
    float splash;
    float scroll;
    float mist;
    char *sound;
    unsigned char playing;
    unsigned char place;
} State;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x14];
    Data *data;
    State *state;
    char pad5C[0x14];
    float scroll;
    char pad74[5];
    unsigned char delay;
} Obj;

extern Handle D_001B1240;
extern Handle D_001B1244;
extern Handle D_001B1248;
extern Sound *D_001B124C;
extern float D_001C7590[];
extern Vec3 D_001C75A8[];
extern float D_001C75F0[];
extern Settings D_002D6500;
extern Settings D_002D6550;
extern Settings D_002D65A0;
extern Matrix D_002D65E8[];

extern int rand(void);
extern void func_1533F0(void *object);
extern Obj *func_111D38(Vec4 *position, float *distance);
extern int func_073EC0(void *argument, void (*callback)(void *), unsigned int key);
extern int func_076C28(const TriggerVolume *volume, const float *point);
extern void func_073DB0(char *sound);
extern void func_073C48(void *object, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume, float pitch, float near, float far);
extern void func_0ED3E0(int texture, Matrix *m, float radius, float spread, float angle, Settings *settings, int burst);
extern void func_0EEB48(int texture, Vec3 *position, Vec4 *direction, Settings *settings);

static inline void Copy3(Vec4 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->z.x = s->z.x;
    d->z.y = s->z.y;
    d->z.z = s->z.z;
    d->z.w = s->z.w;
    d->x.x = s->x.x;
    d->x.y = s->x.y;
    d->x.z = s->x.z;
    d->x.w = s->x.w;
    d->y.x = s->y.x;
    d->y.y = s->y.y;
    d->y.z = s->y.z;
    d->y.w = s->y.w;
    d->w.x = s->w.x;
    d->w.y = s->w.y;
    d->w.z = s->w.z;
    d->w.w = s->w.w;
}

static inline void AddScaled(Vec4 *d, const Vec4 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}

static inline void AddScaled3(Vec3 *d, const Vec4 *a, const Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static inline void PlayLoop(void *object, Sound *sound, char **handle)
{
    if (sound != 0)
        func_073C48(object, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_153598(Obj *o)
{
    State *state = o->state;
    Data *data = o->data;
    float distance;
    Vec4 listener;
    Matrix m;
    float radius;
    int place;

    o->delay--;
    Copy(&listener, &func_111D38(&o->pos, &distance)->pos);
    o->scroll -= (1.0f / 50);
    if (o->scroll < 0.0f)
        o->scroll += 1.0f;
    state->scroll -= 0.0299999993f;
    if (state->scroll < -1.0f)
        state->scroll += 1.0f;
    func_073EC0(o, func_1533F0, 2);
    if (((func_076C28(data->volume, &listener.x) ^ 1) & 0xFF) != 0) {
        if (state->playing) {
            func_073DB0(state->sound);
            state->playing = 0;
        }
        return;
    }
    if (!state->playing) {
        PlayLoop(o, D_001B124C, &state->sound);
        state->playing = 1;
    }
    place = state->place;
    radius = D_001C7590[place];
    CopyMatrix(&m, &D_002D65E8[place]);
    AddScaled(&m.w, &m.z, 0.5f);
    func_0ED3E0(D_001B1240.value, &m, radius, 0.2617993950843811f, 0.7853981852531433f, &D_002D6500, 0);
    state->splash += 30.0f * (1.0f / 25);
    if (state->splash >= 1.0f) {
        state->splash -= 1.0f;
        func_0ED3E0(D_001B1244.value, &m, radius, 0.0f, 0.0f, &D_002D6550, 1);
    }
    state->mist += (0.3333333432674408f * STEP);
    if (state->mist >= 1.0f) {
        Vec3 position;

        state->mist -= 1.0f;
        AddScaled3(&position, &m.w, &m.x, RandomRange(-radius, radius));
        position.y += 0.15f;
        func_0EEB48(D_001B1248.value, &position, &m.z, &D_002D65A0);
    }
    if (D_001C75F0[place] != 0.0f) {
        Copy3(&m.w, &D_001C75A8[place]);
        func_0ED3E0(D_001B1244.value, &m, D_001C75F0[place], 0.2617993950843811f, 0.7853981852531433f, &D_002D6500, 0);
    }
}

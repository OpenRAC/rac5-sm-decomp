/* RAC5 role
 * Symbol: func_181FC0
 * Name: UpdateLvl09Shocker
 * Kind: inferred
 * Subsystem: Moby classes / Lvl09Shocker
 * Confidence: medium
 * Behavior: Per-frame update of a shocker with six modes. Modes 0 and 1 only
 *   switch to the next mode, 2 and 3 do nothing. In mode 5 it charges for a
 *   configured delay: in the second half it draws its glow with rising
 *   strength, then it switches on. In mode 4 the beam is on for a configured
 *   duration: it starts its sound once, damages the player and, when a player
 *   flag is not set, the partner object inside the beam volume with a
 *   per-level value, and draws two beam layers along its forward axis whose
 *   textures scroll with different speeds. At the end it stops the sound, goes
 *   back to mode 5 and switches on the next linked shocker.
 * Evidence: The class name Lvl09Shocker is the one the worklist gives for
 *   this function; func_182790 sets the mode byte and func_182860 is the
 *   accepted activation of a linked object. The two layers use the texture
 *   handles D_001F252C and D_001F2534 with the mesh D_0037E3D0. func_0198A0 as
 *   a call for the partner object is taken from its accepted wrapper.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x183420
 */

/* LEVEL_09.REL:0x183420 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float u;
    float v;
} Vec2;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Object Object;

typedef struct {
    float width;
    float length;
    void *volume;
    int unk0C;
    Object *next;
    void *trigger;
    float duration;
    float delay;
    unsigned char unk20;
    unsigned char has_sound;
} Config;

typedef struct {
    Vec2 inner;
    Vec2 outer;
    float glow;
    void *voice;
} State;

struct Object {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[0x14];
    float timer;
};

typedef struct {
    Matrix matrix;
    char pad040[0x920];
    unsigned long flags;
} Player;

typedef struct {
    int handle;
} Texture;

typedef struct {
    int kind;
    Vec3 *matrix;
    Vec2 offset;
    Vec2 scale;
    unsigned int color;
} DrawParams;

typedef struct {
    char pad00[0x20];
    float values[4][4][4];
} Tuning;

extern "C" {
extern unsigned int D_001E0274;
extern Texture D_001F252C;
extern Texture D_001F2534;
extern Sound *D_001F2544;
extern Tuning D_00203A00;
extern int D_002043F0;
extern Vec2 D_0020C730;
extern Player D_0021C8C0;
extern int D_00283DA8[];
extern int D_00283DB0[];
extern int D_00283DB8[];
extern int D_0037E3D0[];

extern float floorf(float x);
extern void *memset(void *p, int value, unsigned int size);
extern void func_0196E8(Vec3 *out);
extern Matrix *func_019750(void);
extern int func_0198A0(int element, int hit_class, Vec4 *point, Object *source, Object *owner, float damage, float height);
extern int func_027298(void);
extern int func_038170(float damage, int element, int hit_class, Vec4 *point, Object *direction, Object *source);
extern void func_07D450(Object *object, Sound *sound, void **voice, int loop, int a, int b, unsigned char priority, int c, float volume, float pitch, float near, float far);
extern void func_07D5B8(void *voice);
extern int func_0810E8(void *volume, Vec3 *point);
extern int func_095220(int *model, int count, int texture, int d, int e, DrawParams *params, unsigned int view);
extern void func_095D88(void (*callback)(void *render, Object *object), Object *object, int a, int index);
extern void func_11D030(Vec3 *out, Object *object);
extern void func_182790(Object *object, int mode);
extern void func_182860(Object *object);
extern int func_182880(Object *object);
extern void func_1829B8(void *render, Object *object);
void func_181FC0(Object *object);
}

static __inline__ float GetTuning(int column)
{
    return D_00203A00.values[D_002043F0 - 1][func_027298()][column];
}

static __inline__ void AddScaled(Vec3 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Advance(Vec3 *v, const Vec4 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Fraction(float x)
{
    return x - floorf(x);
}

static __inline__ void Draw(int *model, int count, int texture, DrawParams *params)
{
    unsigned int i;
    int mask;

    for (i = 0; i < 1; i++) {
        mask = 1 << i;
        if (D_001E0274 & mask) {
            D_00283DA8[i] = 0;
            D_00283DB0[i] = 0;
            D_00283DB8[i] = -1;
            func_095220(model, count, texture, 0, 0, params, i);
        }
    }
}

static __inline__ void DrawBeam(int *model, int count, int texture, Vec3 *matrix, const Vec2 *offset, const Vec2 *scale, unsigned int color)
{
    DrawParams params;

    params.kind = 15;
    params.matrix = matrix;
    params.offset = *offset;
    params.scale = *scale;
    params.color = color;
    Draw(model, count, texture, &params);
}

static __inline__ void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound)
        func_07D450(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_181FC0(Object *object)
{
    Config *config = object->config;
    State *state = object->state;

    switch (object->mode) {
    case 0:
        func_182790(object, 4);
        break;
    case 1:
        func_182790(object, 3);
        break;
    case 2:
    case 3:
        break;
    case 4: {
        Player *player;
        Vec3 point;
        Vec3 center;
        Vec3 matrix[4];
        Vec2 scale;
        Vec2 offset;

        object->timer += (1.0f / 25.0f);
        func_095D88(func_1829B8, object, 0, 0);
        state->glow = 1.0f;
        if (config->has_sound && state->voice == 0)
            PlaySound(object, D_001F2544, &state->voice);
        if (object->timer >= config->duration) {
            if (state->voice) {
                func_07D5B8(state->voice);
                state->voice = 0;
            }
            func_182790(object, 5);
            if (config->next)
                func_182860(config->next);
            break;
        }
        player = &D_0021C8C0;
        AddScaled(&point, &player->matrix.position, &player->matrix.up, 0.5f);
        if (func_0810E8(config->volume, &point))
            func_038170(GetTuning(2), 0, 2, &object->matrix.position, object, object);
        if (!(player->flags & 0x40000000000UL)) {
            func_0196E8(&point);
            Advance(&point, &func_019750()->up, 0.5f);
            if (func_0810E8(config->volume, &point))
                func_0198A0(0, 2, &object->matrix.position, object, object, GetTuning(2), 0.0f);
        }
        AddScaled(&center, &object->matrix.position, &object->matrix.forward, config->length * 0.5f);
        func_11D030(matrix, object);
        Copy(&matrix[3], &center);
        Scale(&matrix[2], config->length * 0.5f);
        Scale(&matrix[0], config->width);
        Scale(&matrix[1], config->width);
        scale = D_0020C730;
        {
            Vec2 fraction;
            DrawParams params;
            DrawParams *p;

            memset(&fraction, 0, sizeof(fraction));
            fraction.u = Fraction(state->inner.u);
            fraction.v = Fraction(state->inner.v);
            offset = fraction;
            p = &params;
            p->kind = 15;
            p->matrix = matrix;
            p->offset = offset;
            p->scale = scale;
            p->color = 0xFFFF0000;
            Draw(D_0037E3D0, 22, D_001F252C.handle, p);
        }
        state->inner.u += 0.0f;
        state->inner.v += 0.18f;
        func_11D030(matrix, object);
        Copy(&matrix[3], &center);
        Scale(&matrix[2], config->length * 0.5f);
        Scale(&matrix[0], config->width * 0.9f);
        Scale(&matrix[1], config->width * 0.9f);
        scale.v = 1.0f;
        scale.u = 1.0f;
        offset.u = Fraction(state->inner.u);
        offset.v = Fraction(state->inner.v);
        DrawBeam(D_0037E3D0, 22, D_001F2534.handle, matrix, &offset, &scale, 0xFFCC9900);
        state->outer.u += (0.10000001f * STEP);
        state->outer.v += (0.10000001f * STEP);
        break;
    }
    case 5: {
        float half;

        object->timer += (1.0f / 25.0f);
        half = config->delay * 0.5f;
        if (object->timer >= half) {
            func_095D88(func_1829B8, object, 0, 0);
            state->glow = object->timer * 0.5f / half + 0.0f;
        }
        if (object->timer >= config->delay)
            func_182790(object, 4);
        func_182880(object);
        break;
    }
    }
}

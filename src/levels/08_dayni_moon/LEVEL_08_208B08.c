/* RAC5 role
 * Symbol: func_208B08
 * Name: UpdateMuzzleGlow
 * Kind: descriptive
 * Subsystem: Enemies / Beam weapon
 * Confidence: medium
 * Behavior: Updates the glow at the muzzle joint of an actor. While the
 *   charge time has not come near its end it feeds a trail at the muzzle. When
 *   a shot exists the shot is kept at the muzzle and the glow fades out by 17
 *   steps per call while its two halos shrink. Without a shot it either
 *   creates the shot and its sound, or fires (func_20A038) and clears the
 *   request, or lets the halos grow during the charge, stops the hum when the
 *   charge is complete, and draws them. The halos turn and pulse with sine
 *   functions.
 * Evidence: func_084F28 and func_085008 read joint 0x11 of the actor,
 *   func_1ADEC0 creates an object for a target, func_088940 is the start of a
 *   positional sound and func_088AA8 is called with a stored sound word.
 *   func_0A3548 draws a square with a color, a size and a cosine and sine
 *   pair; the sine is derived from the cosine. The four settings per variant
 *   are in D_00278BD0. Which enemy owns it is not established here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x208B08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x208B08 */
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
    float angle;
    float speed;
    float phase;
    float phase_speed;
    float size;
    float range;
    float pad18;
} Halo;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} ModelInfo;

typedef struct {
    char pad00[0x40];
    ModelInfo *info;
} TargetModel;

typedef struct {
    TargetModel *model;
} Target;

typedef struct {
    char pad00[0x20];
    Vec3 position;
} Shot;

typedef struct {
    char pad00[0x0C];
    unsigned int fade_time;
} Trail;

typedef struct {
    char pad00[0x0C];
    Trail *trail;
    unsigned int inner_color;
    unsigned int outer_color;
} Variant;

typedef struct {
    float scale;
    char pad04[0x14];
    unsigned int charge_time;
} Weapon;

typedef struct {
    char pad00[0x46];
    unsigned char fire;
} Actor;

typedef struct {
    char pad00[0x18];
    char trail[0x14];
    Matrix muzzle;
    char pad6C[0x10];
    Shot *shot;
    Target *target;
    void *charge_sound;
    int hum;
    char pad8C[4];
    float fade;
    Halo inner;
    Halo outer;
    unsigned int time;
    unsigned char glow;
    unsigned char phase;
} State;

typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct {
    char pad00[0xB0];
    int texture;
} Textures;

extern Variant D_00278BD0[];
extern Sound *D_003EB338[];
extern Sound *D_003EB348;
extern Textures D_002E7040;
extern int D_0023F334;

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_084F28(Actor *actor, Matrix *out, int joint);
extern void func_085008(Actor *actor, Vec3 *out, int joint);
extern void func_10B208(char *trail, Trail *settings, Matrix *from, int count);
extern Shot *func_1ADEC0(Vec3 *from, Target *target, Actor *actor, Variant *variant, float offset, Sound *sound, float scale);
extern void func_088940(void *source, Sound *sound, void *link, int b, int c, int d, int e, int f, float g, float h, float i, float j);
extern void func_088AA8(int sound);
extern void func_0E70F0(int a, Vec4 *at, unsigned int color, int d, int e, int f, unsigned int g, float f0, float f1, float f2);
extern void func_20A038(State *state, Actor *actor, Vec4 *at, Weapon *weapon);
extern unsigned int func_233E00(float value) __attribute__((const));
extern int func_0A13C8(int view, int layer);
extern void func_0A3548(int queue, Vec4 *at, unsigned int flags, float width, float height, unsigned int color, float c, float s, int priority);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float WrapAngle(float x)
{
    if (x > 3.1415927410125732f)
        x -= 6.2831854820251465f;
    else if (x < -3.1415927410125732f)
        x += 6.2831854820251465f;
    return x;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float square = 1.0f - c * c;
    float s = sqrtf(square);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ void DrawQuad(Vec4 *at, unsigned int flags, float width, float height, unsigned int color, float c, float s, int priority)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int mask = 1 << i;

        if (D_0023F334 & mask)
            func_0A3548(func_0A13C8(i, 0), at, flags, width, height, color, c, s, priority);
    }
}

static __inline__ void Advance(Halo *halo)
{
    halo->angle = WrapAngle(halo->angle + halo->speed);
    halo->phase = WrapAngle(halo->phase + halo->phase_speed);
}

static __inline__ void DrawHalo(Vec4 *at, const Halo *halo, unsigned int color)
{
    unsigned int flags;
    float size;
    float angle;
    float c;

    flags = (D_002E7040.texture << 16) | 0x80007045;
    size = halo->size + halo->range * sinf(halo->phase);
    angle = halo->angle;
    c = cosf(angle);
    DrawQuad(at, flags, size, size, color, c, SinFromCos(angle, c), -50);
}

static __inline__ void PlaySound(void *source, Sound *sound, void *link)
{
    if (sound)
        func_088940(source, sound, link, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
}

void func_208B08(State *state, Actor *actor, Weapon *weapon, int kind)
{
    Variant *variant = &D_00278BD0[kind];
    Vec3 from;

    func_084F28(actor, &state->muzzle, 0x11);
    if (state->time < weapon->charge_time - variant->trail->fade_time)
        func_10B208(state->trail, variant->trail, &state->muzzle, 6);
    if (state->shot) {
        func_085008(actor, &from, 0x11);
        Copy(&state->shot->position, &from);
        if (state->glow == 2) {
            state->fade -= 17.0f;
            if (state->fade < 0.5f) {
                state->glow = 0;
            } else {
                Vec4 *at = &state->muzzle.position;
                unsigned int alpha;
                unsigned int inner;
                unsigned int outer;

                state->outer.size += -0.05000000074505806f;
                state->inner.size += -0.05000000074505806f;
                alpha = func_233E00(state->fade + 0.5f) << 24;
                outer = (variant->outer_color & 0xFFFFFF) | alpha;
                inner = (variant->inner_color & 0xFFFFFF) | alpha;
                Advance(&state->outer);
                DrawHalo(at, &state->outer, outer);
                Advance(&state->inner);
                DrawHalo(at, &state->inner, inner);
            }
        }
    } else if (state->phase == 3 && actor->fire == 2) {
        Sound *hum;

        actor->fire = 3;
        func_085008(actor, &from, 0x11);
        hum = 0;
        if (state->target->model->info->id == 0x472C7FA9)
            hum = D_003EB338[5];
        state->shot = func_1ADEC0(&from, state->target, actor, variant, 0.4000000059604645f, hum, weapon->scale);
        PlaySound(state->shot, D_003EB338[0], 0);
    } else if (actor->fire == 1) {
        func_0E70F0(0, &state->muzzle.position, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF, 1.0f, 0.0f, 0.10000000149011612f);
        func_20A038(state, actor, &state->muzzle.position, weapon);
        actor->fire = 0;
    } else if (state->glow == 1) {
        Vec4 *at;

        if (state->time < weapon->charge_time) {
            state->outer.size += 0.0033333336468786f;
            state->inner.size += 0.0026666666381061077f;
        } else if (state->time == weapon->charge_time) {
            func_088AA8(state->hum);
            PlaySound(actor, D_003EB348, &state->charge_sound);
        }
        at = &state->muzzle.position;
        Advance(&state->outer);
        DrawHalo(at, &state->outer, variant->outer_color);
        Advance(&state->inner);
        DrawHalo(at, &state->inner, variant->inner_color);
    }
}

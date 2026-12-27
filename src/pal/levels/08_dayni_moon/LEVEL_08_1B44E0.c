/* RAC5 role
 * Symbol: func_1B44E0
 * Name: UpdateLunaBossBomb
 * Kind: descriptive
 * Subsystem: Moby classes / LunaBossBomb
 * Confidence: high
 * Behavior: Per-frame update of a bomb thrown by the boss. In state 0 it
 *   spins, moves along its velocity under gravity and draws its landing
 *   shadow; when the timer runs out it jumps to the target point, plays a
 *   sound and enters state 1. In state 1 it shrinks over one second and emits
 *   smoke, then it is hidden. A second mode drives the explosion: it fades in
 *   for half a second, stays for 18 frames, and at the end the object is
 *   destroyed.
 * Evidence: The function is the update slot of the LunaBossBomb class.
 *   func_13A840 rotates two axes by a sine and a cosine, func_080010 updates
 *   the shadow at the target point, func_088940 plays the sound D_003E7BB0 and
 *   func_0845F8 destroys an object. func_231698 emits particles from a rate
 *   counter. func_1B4DA8 hits the player when a sphere of the given radius
 *   touches one of the player's shapes.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B5988
 */

/* LEVEL_08.REL:0x1B5988 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

typedef struct {
    Vec3 position;
    float drag;
    float height;
    char *preset;
} Emission;

typedef struct {
    Vec3 target;
    Vec3 velocity;
    float shadow[10];
    float smoke;
    float glow;
} BombData;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char mode;
    char pad47[0x11];
    BombData *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Moby;

extern struct {
    Sound *sound;
} D_003E7BB0;
extern char D_003E7BD8[];
extern struct {
    int id;
} D_00251D84;
extern const float D_00259228;
extern float D_00261B08[];

extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void func_080010(float *shadow, Vec3 *position, float *direction, int mode, float t);
extern void func_0845F8(Moby *moby, int notify);
extern void func_088940(Moby *moby, Sound *sound, void *handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_13A840(Vec4 *outA, Vec4 *outB, Vec4 *a, Vec4 *b, float sine, float cosine);
extern void func_1B4DA8(Moby *moby, float intensity);
extern void func_231698(int stream, Emission *emission, int count, float time, float step);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void CopyVec3(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec3(Vec3 *out, Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void ScaleVec3(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void PlaySound(Moby *moby, Sound *sound)
{
    if (sound)
        func_088940(moby, sound, 0, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

static __inline__ void EmitSmoke(int stream, Emission *emission, float rate, float step, float *carried)
{
    float before = *carried;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        func_231698(stream, emission, (int)whole, (1.0f - before) * step, step);
        *carried = total - whole;
    } else {
        *carried = total;
    }
}

void func_1B44E0(Moby *moby)
{
    BombData *data = moby->data;

    switch (moby->state) {
    case 0: {
        float cosine = cosf((0.41887906f * STEP));
        float sine = SineFromCosine((0.41887906f * STEP), cosine);

        func_13A840(&moby->up, &moby->forward, &moby->up, &moby->forward, sine, cosine);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            CopyVec3((Vec3 *)&moby->position, &data->target);
            moby->state = 1;
            data->smoke = 0.0f;
            moby->mode = 1;
            moby->timer = 1.0f;
            data->glow = 1.0f;
            PlaySound(moby, D_003E7BB0.sound);
        } else {
            AddVec3((Vec3 *)&moby->position, &data->velocity);
            data->velocity.y -= (0.011111112f * STEP * STEP);
            func_080010(data->shadow, &data->target, D_00261B08, 2, D_00259228);
        }
        break;
    }
    case 1: {
        float before = moby->timer;

        moby->timer -= (1.0f / 25);
        if (moby->timer <= 0.0f) {
            moby->state = 2;
            moby->flags |= 0x20;
        } else {
            Emission emission;

            ScaleVec3((Vec3 *)&moby->up, moby->timer / before);
            CopyVec3(&emission.position, (Vec3 *)&moby->position);
            emission.height = emission.position.y + 0.3f;
            emission.preset = D_003E7BD8;
            emission.drag = 0.98f;
            EmitSmoke(D_00251D84.id, &emission, 4.0f, 0.25f, &data->smoke);
        }
        break;
    }
    }

    switch (moby->mode) {
    case 1:
        data->glow -= (1.0f / 12);
        if (data->glow <= 0.0f) {
            moby->mode = 2;
            data->glow = 18.0f;
            func_1B4DA8(moby, 2.0f);
        } else {
            func_1B4DA8(moby, (1.0f - data->glow) * 2.0f);
        }
        break;
    case 2:
        func_1B4DA8(moby, 2.0f);
        data->glow -= 1.0f;
        if (data->glow <= 0.0f)
            func_0845F8(moby, 1);
        break;
    }
}

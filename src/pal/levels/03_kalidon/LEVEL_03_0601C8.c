/* RAC5 role
 * Symbol: func_0601C8
 * Name: ChangeFlightMode
 * Kind: descriptive
 * Subsystem: Player / Giant flight
 * Confidence: medium
 * Behavior: Changes the movement mode of the flying player from one value to
 *   another; it does nothing for equal modes, without a player, or when the
 *   player already has the new mode. Leaving mode 3 plays a stop sound and
 *   leaving mode 5 shows the attached object again and copies a counter.
 *   Entering mode 3 sets the pitch and plays the start sound; entering mode 4
 *   combines the player's push with the flight direction into new heading and
 *   drift vectors, lengths and climb speed; entering mode 5 hides the attached
 *   object and stops its voice. At the end the new mode is stored.
 * Evidence: The accepted flight updates call it with the current mode and
 *   the values 4 and 5, func_0807B0 plays a positional sound with volume,
 *   pitch and distances, and func_080918 stops one. The names of the modes and
 *   the object behind the flags bit 0x20 are still unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x060348
 */

/* LEVEL_03.REL:0x060348 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float value;
    float target;
    float velocity;
    float gain;
    float damping;
    float limit;
} Smoother;

typedef struct {
    char pad_00[0x2C];
    void *effect;
} Table;

typedef struct {
    char pad_00[0x54];
    Table *table;
} Setup;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad_00[0x64];
    int flags;
} Object;

typedef struct {
    Vec4 direction;
    char pad_010[0x40];
    Smoother smoothers[9];
    char pad_128[0xC];
    float climb;
    char pad_138[0x1C];
    float pitch;
    char pad_158[0x10];
    Setup *setup;
    Object *object;
    char pad_170[4];
    char *voice;
    char pad_178[0x14];
    Sound *start_sound;
    Sound *stop_sound;
    char pad_194[8];
    float speed_change;
    char pad_1A0[4];
    float fire_delay;
    char pad_1A8[4];
    float fire_time;
    float fire_limit;
} FlightState;

typedef struct {
    char pad_000[0x108];
    unsigned short mode;
    char pad_10A[0xAE];
    float lift;
    char pad_1BC[0x44];
    Vec4 heading;
    Vec4 drift;
    char pad_220[0x1C];
    float push;
    float drift_push;
} Player;

typedef struct {
    char pad_00[0xC];
    float pitch;
} Handling;

extern FlightState D_00253DF8;
extern Handling D_0020CF90;
extern int D_0020C638;
extern int D_0020CF40;
extern int D_0020CF44;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void func_0807B0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_080918(char *record);
extern void func_134290(void *effect);
extern double func_202F18(double a, double b);
extern double func_202F70(double a, double b);
extern int func_203500(double a, double b);
extern float func_2036E0(double value);
extern double func_2039D0(float value);

static __inline__ void Play(Object *object, Sound *sound)
{
    if (sound != 0)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(Vec4 *d, float k, Vec4 *s)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void ScaleBy(Vec4 *d, Vec4 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static __inline__ void Copy(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float LengthSquared(Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square;
    float length;
    float inverse;

    square = LengthSquared(v);
    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ float *Clamp(float *x, float *low, float *high)
{
    return *x < *low ? low : *high < *x ? high : x;
}

void func_0601C8(Player *player, unsigned char from, unsigned char to)
{
    void *effect;

    effect = 0;
    if (D_00253DF8.setup->table != 0)
        effect = D_00253DF8.setup->table->effect;
    if (from == to || player == 0 || player->mode == to)
        return;
    switch (from) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        if (to != 0 && to != 5)
            Play(D_00253DF8.object, D_00253DF8.stop_sound);
        break;
    case 5:
        if (D_00253DF8.object != 0)
            D_00253DF8.object->flags &= ~0x20;
        D_0020CF40 = D_0020C638;
        D_0020CF44++;
        break;
    }
    switch (to) {
    case 0:
    case 1:
        break;
    case 2:
        player->lift = 0.0f;
        break;
    case 3:
        D_00253DF8.speed_change = 0.0f;
        if (from == 4)
            D_00253DF8.smoothers[1].target = D_00253DF8.smoothers[1].value;
        D_00253DF8.pitch = -D_00253DF8.smoothers[1].target / D_0020CF90.pitch;
        Play(D_00253DF8.object, D_00253DF8.start_sound);
        break;
    case 4:
        func_134290(effect);
        D_00253DF8.fire_time = 0.0f;
        if (from != 3) {
            if (fabsf(D_00253DF8.direction.y) >= 0.99f) {
                D_00253DF8.climb = (0.15f * STEP);
            } else {
                Vec4 heading;
                Vec4 drift;
                Vec4 kick;
                float low;
                float high;
                float length;
                float *limited;
                FlightState *state;
                double zero;
                double climb;

                Scale(&heading, player->push, &player->heading);
                Scale(&drift, player->push, &player->drift);
                ScaleBy(&kick, &D_00253DF8.direction, (0.15f * STEP));
                low = D_00253DF8.fire_time;
                high = 10000.0f;
                limited = Clamp(&heading.y, &low, &high);
                state = &D_00253DF8;
                zero = 0.0;
                climb = func_2039D0(kick.y);
                if (func_203500(climb, zero) < 0)
                    climb = func_202F70(zero, climb);
                state->climb = func_2036E0(func_202F18(climb, func_2039D0(*limited)));
                heading.x += kick.x;
                heading.z += kick.z;
                length = Length(&heading);
                if (player->push < length)
                    player->push = length;
                Copy(&player->heading, &heading);
                Normalize(&player->heading);
                drift.x += kick.x;
                drift.z += kick.z;
                length = Length(&drift);
                if (player->drift_push < length)
                    player->drift_push = length;
                Copy(&player->drift, &drift);
                Normalize(&player->drift);
            }
        } else {
            D_00253DF8.climb = player->heading.y * player->push;
            if (D_00253DF8.fire_limit > D_00253DF8.fire_time)
                D_00253DF8.climb -= D_00253DF8.fire_limit * (0.004f * (STEP * STEP));
        }
        D_00253DF8.fire_delay = 5.0f;
        break;
    case 5:
        if (D_00253DF8.object != 0)
            D_00253DF8.object->flags |= 0x20;
        if (D_00253DF8.voice != 0)
            func_080918(D_00253DF8.voice);
        break;
    }
    player->mode = to;
}

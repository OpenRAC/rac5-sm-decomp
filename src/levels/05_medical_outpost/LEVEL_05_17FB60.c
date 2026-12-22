/* RAC5 role
 * Symbol: func_17FB60
 * Name: Lvl05Image::update
 * Kind: inferred
 * Subsystem: Level 05 / Image
 * Confidence: high
 * Behavior: Updates a picture that drifts near the player. While hidden it
 *   waits for the player to stand in its volume, then starts at a random
 *   point. While shown it flies toward its target with a spring on the
 *   direction, picks a new target when it is close, and fades in, stays for a
 *   random time and fades out again. It fades out early when the player leaves
 *   the volume.
 * Evidence: The class table of the level gives the name Lvl05Image::update.
 *   func_082088 tests the volume against the position from func_0198F0,
 *   func_082848 picks the start point, func_1802B8 a target, and func_1801B0
 *   draws the picture. The top byte of the color follows the timer.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17FB60; one complete USA placement
 */

/* LEVEL_05.REL:0x17FB60 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct TriggerVolume TriggerVolume;
typedef struct Emitter Emitter;

typedef struct Config {
    float show_time;
    float hide_time;
    float show_spread;
    float hide_spread;
    TriggerVolume *volume;
    Emitter *emitter;
    float range;
    float speed;
} Config;

typedef struct State {
    char pad00[0xC];
    Vec3 direction;
    Vec3 target;
    Vec3 rate;
} State;

typedef struct Image {
    char pad00[0x20];
    Vec3 front;
    char pad2C[4];
    Vec3 pos;
    char pad3C[9];
    unsigned char active;
    unsigned char phase;
    char pad47[0xD];
    Config *config;
    State *state;
    char pad5C[0xC];
    unsigned int color;
    char pad6C[4];
    float timer;
} Image;

typedef struct SpringSettings {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_001DE61C;
extern SpringSettings D_00210BB8;

extern int rand(void);
extern float sqrtf(float x);
extern void *func_0198F0(void);
extern int func_082088(const TriggerVolume *volume, const float *point);
extern void func_082848(Emitter *emitter, Vec3 *out);
extern void func_1801B0(Image *o);
extern void func_1802B8(Image *o);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float Random(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Copy(Vec3 *o, const Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static inline void Scale(Vec3 *o, float k)
{
    o->x *= k;
    o->y *= k;
    o->z *= k;
}

static inline float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (square < 2.3841858e-7f)
        return 0.0f;
    length = Sqrt(square);
    Scale(v, 1.0f / length);
    return length;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE61C * 59.998802185058594f);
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

static inline void SpringVector(Vec3 *value, Vec3 *rate, const Vec3 *target, const SpringSettings *settings)
{
    Spring(&value->x, &rate->x, target->x, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->y, &rate->y, target->y, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->z, &rate->z, target->z, settings->stiffness, settings->damping, settings->limit);
}

void func_17FB60(Image *o)
{
    Config *config = o->config;
    State *state = o->state;

    if (!o->active) {
        if (func_082088(config->volume, func_0198F0()) && o->phase == 0) {
            o->timer -= 0.033333335f;
            if (o->timer <= 0.0f) {
                if (config->emitter != 0)
                    func_082848(config->emitter, &o->pos);
                Copy(&state->direction, &o->front);
                func_1802B8(o);
                o->active = 1;
                o->color = 0xFFFFFF;
                o->timer = 0.0f;
                o->phase = 0;
            }
        }
    } else {
        Vec3 delta;
        float distance;

        if (o->phase != 2 && !func_082088(config->volume, func_0198F0())) {
            o->phase = 2;
            o->timer = 0.0f;
        }
        AddScaled(&o->pos, &o->pos, &state->direction, config->speed);
        Sub(&delta, &state->target, &o->pos);
        distance = Normalize(&delta);
        SpringVector(&state->direction, &state->rate, &delta, &D_00210BB8);
        if (distance <= config->speed)
            func_1802B8(o);
        if (o->phase == 0) {
            o->timer += 0.016666668f;
            if (o->timer > 1.0f)
                o->timer = 1.0f;
            o->color = (o->color & 0xFFFFFF) | (int)(o->timer * 255.0f) << 24;
            if (o->timer == 1.0f) {
                o->phase = 1;
                o->timer = config->show_time + Random(-config->show_spread, config->show_spread);
            }
        } else if (o->phase == 1) {
            o->timer -= 0.033333335f;
            if (o->timer <= 0.0f) {
                o->timer = 0.0f;
                o->phase = 2;
            }
        } else if (o->phase == 2) {
            o->timer += 0.016666668f;
            if (o->timer > 1.0f)
                o->timer = 1.0f;
            o->color = (o->color & 0xFFFFFF) | ((int)(o->timer * -255.0f) + 255) << 24;
            if (o->timer == 1.0f) {
                o->active = 0;
                o->phase = 0;
                o->timer = config->hide_time + Random(-config->hide_spread, config->hide_spread);
            }
        }
        func_1801B0(o);
    }
}

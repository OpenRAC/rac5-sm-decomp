/* RAC5 role
 * Symbol: func_15EBB8
 * Name: MegaCannonShot::update
 * Kind: recovered
 * Subsystem: Multiplayer / Mega cannon
 * Confidence: high
 * Behavior: Runs the states of a mega cannon shot. While charging it emits
 *   growing sparks at the muzzle and brightens the beam. In flight it moves
 *   the end of the beam forward with rising speed until the range is reached;
 *   if something was hit it shakes the view, tells the cannon, damages every
 *   object within 15 units of the hit point and plays the impact sound. Then
 *   the beam fades out and the object is removed.
 * Evidence: The class name comes from the callback table. func_0D1E40
 *   creates a particle from position, velocity, colour, texture and motion
 *   values, func_01A0A0 collects the objects around a point, func_072BC8 plays
 *   a positional sound and func_06F008 removes an object. func_159D88 receives
 *   the cannon kept by the shot. The meaning of the numeric arguments of
 *   func_011F40 (two squared distances and three small values) is read from
 *   its use.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x15FED8
 */

/* LEVEL_18.REL:0x15FED8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *object, int kind, int damage, Vec3 *from, int a, Object *source, float force);
} Info;

typedef struct {
    char pad_00[4];
    Vec3 *direction;
    void *cannon;
    char pad_0C[0x118];
    Vec3 beam_end;
    float time;
    float distance;
    char pad_138[4];
    float start_glow;
    float end_glow;
    float range;
    Vec3 hit_pos;
    int flags;
    unsigned char has_hit;
} Shot;

struct Object {
    Matrix matrix;
    Info *info;
    unsigned char model;
    unsigned char state;
    char pad_46[0x12];
    Shot *shot;
    char pad_5C[0x14];
    float timer;
};

extern Sound *D_001BF274;
extern float D_002E55C0;
extern float D_002E55C4;

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern void *func_0D1E40(int emitter, Vec3 *pos, Vec3 *velocity, unsigned int colour, int kind, int texture, int blend, int front, int flags, unsigned char fade, float size, float size_step, float frames, float spin, float drag, float gravity, float glow);
extern void func_011F40(Vec3 *pos, float near_square, float far_square, float low, float strength, float time);
extern void func_159D88(void *cannon);
extern unsigned int func_01A0A0(Object **out, int max, Vec3 *pos, int all_of, int any_of, int none_of, int a, float range);
extern void func_072BC8(void *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_06F008(Object *object, int mode);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static inline float RandomTo(float range)
{
    return range * ((float)rand() * 4.656612873077393e-10f);
}

static inline float Random(float low, float high)
{
    return low + RandomTo(high - low);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static inline float Pulse(float t)
{
    return sinf((t + t - 1.0f) * 1.5707964f) * 0.5f + 0.5f;
}

void func_15EBB8(Object *object, float step)
{
    Shot *shot = object->shot;
    Vec3 velocity;

    object->timer -= 1.0f;
    shot->time += step;
    switch (object->state) {
    case 0: {
        float t = 1.0f - object->timer / 25.0f;
        float size;
        unsigned int frames;

        if (t < 0.0f)
            t = 0.0f;
        size = Random(t * 5.0f + 4.0f - 1.0f, t * 5.0f + 4.0f);
        frames = RandomInt(11) + 2;
        Scale(&velocity, &object->matrix.front, -(1.0f / 25.0f));
        shot->end_glow = t;
        shot->start_glow = Pulse(t);
        func_0D1E40(0, &object->matrix.pos, &velocity, 0xC0FF6060, 1, 0x53, 0, 1, 0, 1, size, 0.0f, frames, (6.000119f / STEP), -(0.10000001f * STEP), -(0.5f * STEP), D_002E55C0);
        Advance(&shot->beam_end, &object->matrix.pos, shot->direction, t + 1.0f);
        if (object->timer < 0.0f) {
            shot->end_glow = 1.0f;
            shot->distance = 40.0f;
            shot->start_glow = 1.0f;
            object->timer = 25.0f;
            object->state = 1;
        }
        break;
    }
    case 1: {
        float size = Random(5.0f, 6.0f);
        float distance;
        unsigned int frames = RandomInt(2) + 2;

        Scale(&velocity, &object->matrix.front, -(1.0f / 25.0f));
        func_0D1E40(0, &object->matrix.pos, &velocity, 0xD0FF6060, 1, 0x53, 0, 1, 0, 1, size, 0.0f, frames, (6.000119f / STEP), -(0.10000001f * STEP), -(0.5f * STEP), D_002E55C4);
        distance = Distance(&shot->beam_end, &object->matrix.pos);
        if (distance < shot->range) {
            Advance(&shot->beam_end, &shot->beam_end, shot->direction, shot->distance);
            shot->distance += (3.3333337f * STEP * STEP);
        } else if (shot->has_hit) {
            Object *targets[32];
            Vec3 from;
            int count;
            int i;

            shot->distance = 0.0f;
            distance = shot->range;
            Advance(&shot->beam_end, &object->matrix.pos, shot->direction, distance);
            shot->flags |= 1;
            object->timer = 25.0f;
            object->state = 2;
            func_011F40(&object->matrix.pos, 625.0f, 14400.0f, 0.0f, 40.0f, 40.0f);
            if (shot->cannon != 0)
                func_159D88(shot->cannon);
            count = func_01A0A0(targets, 32, &shot->hit_pos, 0x129, 0x101, 0x36, 1, 15.0f);
            Copy(&from, &shot->hit_pos);
            for (i = 0; i < count; i++) {
                Object *target = targets[i];

                if (target->info->hit != 0)
                    target->info->hit(target, 0, 3, &from, 0, object, 1000.0f);
            }
            if (D_001BF274 != 0)
                func_072BC8(object, D_001BF274, 0, 0, 0, 0, 0, 1, D_001BF274->volume, D_001BF274->pitch, D_001BF274->near_distance, D_001BF274->far_distance);
        }
        if (object->timer < 0.0f) {
            object->state = 2;
            object->timer = 25.0f;
        }
        break;
    }
    case 2: {
        float t = object->timer / 25.0f;

        if (t > 1.0f)
            t = 1.0f;
        shot->start_glow = t;
        shot->end_glow = Pulse(t);
        if (object->timer < 0.0f)
            object->state = 3;
        break;
    }
    case 3:
        func_06F008(object, 1);
        break;
    }
}

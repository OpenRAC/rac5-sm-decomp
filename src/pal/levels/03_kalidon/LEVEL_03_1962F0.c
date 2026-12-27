/* RAC5 role
 * Symbol: func_1962F0
 * Name: Lvl3SinkingPlatformUpdate
 * Kind: descriptive
 * Subsystem: Level / Moving Platforms
 * Confidence: high
 * Behavior: Updates one sinking platform. At rest it waits until the player
 *   stands on it. Then it shakes for 1.25 seconds: every 0.15 seconds it picks
 *   a new random tilt near the up direction and blends its axes towards it.
 *   After that it sinks by a fixed step per call together with the player,
 *   waits four seconds below, and rises back to its first height with a smooth
 *   curve before it returns to rest. The class callback for a moved object is
 *   called while the platform moves.
 * Evidence: The class table names this slot Lvl3SinkingPlatform::update. The
 *   state byte takes the values 0 to 4 and the seconds are added from the
 *   argument or from a fixed step of one thirtieth. D_0024FFC0 is the player:
 *   its ground pointer is compared with the platform and its height is lowered
 *   together with it. D_00230D88 is added to the random offset before
 *   normalizing, so it holds the up direction.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1977F0
 */

/* LEVEL_03.REL:0x1977F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Row {
    Vec3 v;
    float w;
} Row;

typedef struct Platform Platform;

typedef struct Methods {
    char pad_00[0x28];
    int (*moved)(Platform *o);
} Methods;

typedef struct Class {
    char pad_00[0x10];
    Methods *methods;
} Class;

typedef struct Shake {
    Vec3 target;
    float pad_0C;
    Vec3 start;
    float time;
    float blend;
    float step;
    float top;
    float bottom;
} Shake;

struct Platform {
    Row right;
    Row up;
    Row forward;
    Row pos;
    Class *cls;
    char pad_44;
    unsigned char state;
    char pad_46[0xE];
    Shake *shake;
    char pad_58[0x18];
    float timer;
};

typedef struct Player {
    char pad_000[0x334];
    Platform *ground;
    char pad_338[0x628];
    unsigned long flags;
    char pad_968[0x140];
    float y;
} Player;

extern Player D_0024FFC0;
extern Vec3 D_00230D88;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SinFromCos(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.3841858e-07f)) {
        float k = 1.0f / Sqrt(length);

        v->x = v->x * k;
        v->y = v->y * k;
        v->z = v->z * k;
    }
}

static inline void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float s;
    float radius;

    v->z = rand() * 9.313226e-10f - 1.0f;
    angle = rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = c * radius;
    v->y = s * radius;
}

static inline float Smooth(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static inline void SmoothVector(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    d->x = Smooth(&a->x, &b->x, t);
    d->y = Smooth(&a->y, &b->y, t);
    d->z = Smooth(&a->z, &b->z, t);
}

static inline void PickTilt(Platform *o, Shake *shake)
{
    o->timer = 0.15f;
    Copy(&shake->start, &o->up.v);
    RandomDirection(&shake->target);
    Scale(&shake->target, &shake->target, 0.05f);
    Add(&shake->target, &shake->target, &D_00230D88);
    Normalize(&shake->target);
    shake->blend = 0.0f;
    shake->step = (0.22222222f * STEP);
}

static inline Player *GetPlayer(void)
{
    return &D_0024FFC0;
}

static inline void NotifyMoved(Platform *o)
{
    if (o->cls->methods->moved != 0)
        o->cls->methods->moved(o);
}

void func_1962F0(Platform *o, float dt)
{
    Shake *shake = o->shake;

    if (o->state == 0) {
        if (GetPlayer()->ground == o && (GetPlayer()->flags & 0x200000000) != 0) {
            o->state = 1;
            PickTilt(o, shake);
            shake->time = 0.0f;
        }
    } else if (o->state == 1) {
        o->timer -= dt;
        if (o->timer <= 0.0f) {
            PickTilt(o, shake);
        } else {
            SmoothVector(&o->up.v, &shake->start, &shake->target, shake->blend);
            Normalize(&o->up.v);
            Cross(&o->forward.v, &o->right.v, &o->up.v);
            Cross(&o->right.v, &o->up.v, &o->forward.v);
            shake->blend += shake->step;
        }
        shake->time += dt;
        if (shake->time >= 1.25f) {
            shake->top = o->pos.v.y;
            o->state = 2;
        }
        NotifyMoved(o);
    } else if (o->state == 2) {
        if (GetPlayer()->ground == o && (GetPlayer()->flags & 0x200000000) != 0)
            GetPlayer()->y -= 0.32f;
        o->pos.v.y -= 0.32f;
        if (o->pos.v.y <= -2.0f) {
            o->timer = 0.0f;
            o->state = 3;
        }
        NotifyMoved(o);
    } else if (o->state == 3) {
        o->timer += (1.0f / 25.0f);
        if (o->timer >= 4.0f) {
            shake->bottom = o->pos.v.y;
            o->state = 4;
            o->timer = 0.0f;
            shake->step = (1.0f / 50.0f);
        }
    } else if (o->state == 4) {
        o->timer += shake->step;
        if (o->timer >= 1.0f) {
            o->state = 0;
        } else {
            o->pos.v.y = Smooth(&shake->bottom, &shake->top, o->timer);
            NotifyMoved(o);
        }
    }
}

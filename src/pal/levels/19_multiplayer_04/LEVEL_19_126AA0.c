/* RAC5 role
 * Symbol: func_126AA0
 * Name: Acidbomb::update
 * Kind: recovered
 * Subsystem: Moby / Acidbomb
 * Confidence: high
 * Behavior: Updates an acid bomb. The life and trail timers run down. A bomb
 *   that has landed plays its sound, refreshes the acid pool and is removed
 *   when its life ends. A bomb in flight moves by its velocity and falls with
 *   its gravity. When its life ends in the air it is dropped on the ground
 *   below or removed. Otherwise it casts a ray down and searches for a victim
 *   near the ground, then casts a ray along its path; a hit places the bomb
 *   there and starts the pool, except when the hit is the own body of the
 *   shooter. While the trail timer is set it draws two beams below the bomb,
 *   and it finally turns the matrix by the spin angle.
 * Evidence: config/levels/class_callbacks.tsv names the class Acidbomb and
 *   its update callback for the twin in other levels; func_127290 and
 *   func_1269D8 are the siblings that start the pool and play the impact
 *   sound; func_0D2320 has the same body as the beam builder LEVEL_01_0E3400.
 *   The names of the state fields are inferred from their use.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x127CE8
 */

/* LEVEL_19.REL:0x127CE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Actor Actor;

typedef struct {
    char pad000[0x59C];
    Actor *body;
} Owner;

typedef struct {
    Owner *owner;
    float angle;
    float gravity;
    float life;
    Vec4 velocity;
    Vec4 axis;
    Vec4 start;
    float pad40;
    float trail;
    int level;
    int pad4C;
    int kind;
    char *sound;
} BombState;

struct Actor {
    Matrix matrix;
    char pad40[5];
    u8 mode;
    char pad46[0x12];
    BombState *state;
};

typedef struct {
    Vec3 point;
    float pad0C;
    Actor *actor;
    int type;
    int pad18[2];
} Contact;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    unsigned int color;
    Vec3 position;
    float width;
} BeamEnd;

typedef struct {
    int (*update)(void);
    int pad04;
    BeamEnd ends[2];
} Beam;

extern Sound *D_001BD4F0;
extern Sound *D_001BE66C;
extern Vec4 D_001CDF38;
extern Vec4 D_001CDF48;
extern float D_001D1B30[2];
extern float D_001D1B38[];
extern unsigned int D_001D1B68[2];
extern float D_001E07B0[1];

extern int rand(void);
extern float sqrtf(float x);
extern Actor *func_01A5A0(const Vec4 *position, int a, int b, int c, float radius, int d);
extern int func_01E550(float *output, Contact *contact, const Vec4 *origin, const Vec4 *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_06F9A8(Actor *actor, int now);
extern void func_073660(Actor *actor, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume,
                        float pitch, float near, float far);
extern void func_0737C8(char *handle);
extern Beam *func_0D2320(u8 group, const Vec4 *from, const Vec4 *to, const Vec4 *drift, unsigned int colorA,
                         unsigned int colorB, float width, float life, u8 fadeA, u8 fadeB, int count, int kind, u8 flag,
                         u8 first);
extern int func_0F2860(const Vec4 *position, float *height);
extern void func_103530(Matrix *out, const Vec4 *axis, float angle);
extern void func_104488(Actor *out, const Matrix *a, const Actor *b);
extern void func_1269D8(Actor *actor);
extern void func_127290(Actor *actor, float height, float radius);
extern void func_127328(Actor *actor, int kind, float radius);

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ void KeepAbove(float *value, float *low, float limit)
{
    *low = limit;
    *value = *Larger(low, value);
}

static __inline__ void Offset(Vec4 *out, const Vec4 *base, const Vec4 *a, float s, const Vec4 *b, float t)
{
    float x = base->x + a->x * s;
    float y = base->y + a->y * s;
    float z = base->z + a->z * s;

    out->x = x + b->x * t;
    out->y = y + b->y * t;
    out->z = z + b->z * t;
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y;

    return sqrtf(square + v->z * v->z);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void StopSound(BombState *state)
{
    if (state->sound != 0) {
        func_0737C8(state->sound);
        state->sound = 0;
    }
}

void func_126AA0(Actor *actor, float seconds)
{
    BombState *state = actor->state;
    Owner *owner = state->owner;
    Vec4 from;
    Vec4 delta;
    Contact contact;
    float none;
    float zero;
    float distance;
    int upgraded;

    state->trail -= seconds;
    upgraded = state->level == 2;
    state->life -= seconds;
    zero = 0.0f;
    KeepAbove(&state->life, &none, zero);
    if (actor->mode == 1) {
        if (state->kind == 1) {
            if (D_001BE66C != 0 && state->sound == 0)
                func_073660(actor, D_001BE66C, &state->sound, 0, 0, 0, 0, 1, D_001BE66C->volume, D_001BE66C->pitch,
                            D_001BE66C->near, D_001BE66C->far);
            func_127328(actor, state->level + 9, D_001D1B30[upgraded]);
        }
        if (state->life <= 0.0f) {
            StopSound(state);
            func_06F9A8(actor, 1);
        }
        return;
    }

    Copy(&from, &actor->matrix.position);
    AddScaled(&actor->matrix.position, &state->velocity, D_001E07B0[0]);
    state->velocity.y -= state->gravity * D_001E07B0[0];
    if (actor->mode == 0)
        Copy(&state->start, &actor->matrix.position);
    Subtract(&delta, &actor->matrix.position, &from);
    distance = Length(&delta);
    Normalize(&delta);

    if (state->life <= 0.0f) {
        float height = 0.0f;

        if (func_0F2860(&actor->matrix.position, &height) < 0) {
            func_1269D8(actor);
            func_127328(actor, state->level + 1, D_001D1B38[state->level]);
            func_06F9A8(actor, 1);
        } else {
            func_127290(actor, actor->matrix.position.y - height, D_001D1B38[state->level]);
        }
        return;
    }
    {
        {
            Vec4 down;
            float hit = 5.0f;
            float deepest;

            down.x = -D_001CDF48.x;
            down.y = -D_001CDF48.y;
            down.z = -D_001CDF48.z;
            contact.type = 0;
            if (func_01E550(&hit, &contact, &actor->matrix.position, &down, 10.0f, 0x28, 0, 0) && contact.type != 0) {
                float drop;
                Vec4 point;
                Actor *victim;

                deepest = 5.0f;
                drop = -*Smaller(&hit, &deepest);
                Offset(&point, &actor->matrix.position, &D_001CDF48, drop, &delta, -2.0f);
                victim = func_01A5A0(&point, 0x129, 0x101, 0x22, 2.0f, 1);
                if (victim != 0 && victim != owner->body) {
                    func_127290(actor, victim->matrix.position.y, D_001D1B38[state->level]);
                    return;
                }
            }
        }
    }
    {
        {
            float hit;

            if (func_01E550(&hit, &contact, &from, &delta, distance, 0x28, 0, 0)
                && (contact.type != 2 || contact.actor != owner->body)) {
                Vec4 step;
                float length = distance * hit;
                float scale;

                if (length > 0.11f)
                    length -= 0.1f;
                scale = length / distance;
                Scale(&step, &delta, scale);
                Add(&actor->matrix.position, &from, &step);
                func_127290(actor, actor->matrix.position.y, D_001D1B38[state->level]);
                return;
            }
        }
    }
    if (state->trail != 0.0f) {
        {
            Vec4 below;
            Beam *beam;
            unsigned int color;

            Copy(&below, &actor->matrix.position);
            below.y -= 5.0f;
            beam = func_0D2320(1, &actor->matrix.position, &below, &D_001CDF38, ((Random(191) + 0x40) << 24) | 0xFF, 0xFF,
                               0.1f, (1.5000298f / STEP), 1, 1, 3, 12, 0, 0);
            if (beam != 0)
                beam->ends[1].width = 1.0f;
            color = D_001D1B68[upgraded];
            beam = func_0D2320(0, &actor->matrix.position, &below, &D_001CDF38, Random(3) ? color : 0x308080FF,
                               0x8080FF, 0.05f, (1.5000298f / STEP), 1, 1, 1, 12, 0, 0);
            if (beam != 0)
                beam->ends[1].width = 0.5f;
            state->trail = 0.050000995f;
        }
    }
    {
        {
            Matrix spin;

            func_103530(&spin, &state->axis, state->angle);
            func_104488(actor, &spin, actor);
        }
    }
    actor->matrix.forward.w = actor->matrix.right.w = actor->matrix.up.w = 0.0f;
    actor->matrix.position.w = 1.0f;
}

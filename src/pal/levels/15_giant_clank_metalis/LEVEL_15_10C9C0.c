/* RAC5 role
 * Symbol: func_10C9C0
 * Name: UpdateCannonBallFlight
 * Kind: descriptive
 * Subsystem: Giant Clank / Cannon ball
 * Confidence: high
 * Behavior: Moves a cannon ball one frame along its path. The path position
 *   grows by a fixed step unless the mover is in mode 1 or 2. At the end the
 *   ball enters state 2 when its mover is idle. The position is eased at the
 *   start and at the end, scaled by the path length and added to the origin.
 *   The function then updates the mover, builds the world matrix with a
 *   uniform scale and starts, moves or stops the flight sound 38 by the
 *   distance to the hero.
 * Evidence: D_0016FF50 holds 0x1C-byte state records with an enter and a
 *   leave function. D_002F2FE0 holds 20-byte sound records with the range at
 *   +0x10 and D_0015D5C8 holds 44-byte setup records; both are read at row 38,
 *   the id that is passed to func_12B2C0. D_00177D78 is the hero object with
 *   the position at +0x30.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x10DC48
 */

/* LEVEL_15.REL:0x10DC48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix43 {
    Vec3 axis[3];
    Vec3 pos;
} Matrix43;

typedef struct Ball Ball;

typedef struct State {
    char pad_00[8];
    void (*enter)(Ball *b);
    void (*leave)(Ball *b);
    char pad_10[0xC];
} State;

typedef struct Setup {
    char pad_00[0x70];
    float step;
    float ramp;
} Setup;

typedef struct Voice {
    char pad_00[0x24];
    Vec3 pos;
} Voice;

typedef struct Sound {
    char pad_00[0x10];
    float range;
} Sound;

typedef struct SoundSetup {
    char pad_00[8];
    float f08;
    float f0C;
    float f10;
    char pad_14[0x14];
    float f28;
} SoundSetup;

typedef struct Actor {
    char pad_00[0x30];
    Vec3 pos;
} Actor;

typedef struct Mover {
    char pad_00[0x88];
    Vec3 pos;
    char pad_94[0xC];
    int mode;
} Mover;

struct Ball {
    char pad_000[4];
    int state;
    float t;
    Vec3 start;
    Vec3 up;
    Vec3 alt;
    char pad_030[4];
    Voice *voice;
    char pad_038[0xC];
    Vec3 dir;
    float length;
    Matrix43 local;
    Matrix43 world;
    float rot[4];
    Vec3 cur;
    char pad_0D0[0x12C];
    Vec3 origin;
    char pad_208[0x10];
    float scale;
    char pad_21C[0x10];
    float spin;
    Setup *setup;
    char pad_234[0x104];
    Mover mover;
};

typedef struct StateSet {
    State *states;
    int count;
} StateSet;

extern StateSet D_0016FF50;
extern Actor D_00177D78;
extern float D_002EF6D0;
extern Sound D_002F2FE0[];
extern SoundSetup D_0015D5C8[];
extern char D_002EFA20[];

extern void func_11F430(Mover *m, char *table);
extern void func_10B220(Vec3 *out, Vec3 *d, Setup *setup);
extern void func_1097F0(Ball *b, Vec3 *p, Vec3 *up, Vec3 *alt);
extern void func_0E6200(float *v, float *out, float *n, float a0, float a1);
extern void func_0E8948(Matrix43 *m, float *q);
extern void func_0EC3A0(Matrix43 *out, Matrix43 *a, Matrix43 *b);
extern void func_0ECE10(int flag, Matrix43 *m, float x, float y, float z);
extern void *func_12B2C0(int id, Sound *sound, Vec3 *pos, Voice **out, float f0, float f1, float f2, float f3);
extern void func_12B488(Voice **slot, int id);

static __inline__ void SetState(Ball *b, int state)
{
    State *s = D_0016FF50.states + b->state;

    if (s->leave != 0) {
        s->leave(b);
    }
    b->state = state;
    s = D_0016FF50.states + state;
    if (s->enter != 0) {
        s->enter(b);
    }
}

static __inline__ int GetMode(const Mover *m)
{
    return m->mode;
}

static __inline__ Actor *Hero(void)
{
    return &D_00177D78;
}

static __inline__ float Ease(float t, float ramp)
{
    float slope = 1.0f - ramp;

    if (t < ramp) {
        return t * 0.5f * t / (ramp * slope);
    }
    if (t > slope) {
        float r = 1.0f - t;

        return 1.0f - r * 0.5f * r / (ramp * slope);
    }
    return (t - ramp * 0.5f) / slope;
}

static __inline__ void Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ float DistSq3(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void UpdateSound(int id, Vec3 *pos, Voice **voice)
{
    float d2 = DistSq3(&Hero()->pos, pos);
    Sound *sound = &D_002F2FE0[id];

    if (*voice != 0) {
        (*voice)->pos = *pos;
        if (d2 >= sound->range) {
            func_12B488(voice, id);
        }
    } else if (d2 < sound->range) {
        SoundSetup *s = &D_0015D5C8[id];

        func_12B2C0(id, sound, pos, voice, s->f0C, s->f10, s->f28, s->f08);
    }
}

void func_10C9C0(Ball *b)
{
    Setup *setup = b->setup;
    int mode = GetMode(&b->mover);
    float t = b->t;
    Vec3 base;
    Vec3 d;
    Vec3 p;
    Matrix43 m;

    if (mode != 1 && mode != 2) {
        if (t >= 1.0f) {
            if (mode == 0) {
                SetState(b, 2);
                return;
            }
        } else {
            t += setup->step;
            if (t >= 1.0f) {
                func_11F430(&b->mover, D_002EFA20);
                t = 1.0f;
            }
            b->t = t;
        }
    }
    {
        float e = Ease(t, setup->ramp);

        Add3(&base, &b->origin, &b->start);
        AddScaled3(&b->cur, &base, &b->dir, b->length * e);
    }
    Sub3(&d, &b->cur, &b->start);
    func_10B220(&p, &d, setup);
    b->mover.pos = p;
    func_1097F0(b, &p, &b->up, &b->alt);
    func_0E6200(b->rot, &b->spin, (float *)b->pad_208, (0.5f * STEP), D_002EF6D0);
    func_0E8948(&m, b->rot);
    m.pos = b->cur;
    func_0EC3A0(&b->world, &b->local, &m);
    func_0ECE10(0, &b->world, b->scale, b->scale, b->scale);
    UpdateSound(38, &p, &b->voice);
}

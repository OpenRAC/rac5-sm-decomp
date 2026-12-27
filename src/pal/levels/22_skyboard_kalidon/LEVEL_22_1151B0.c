/* RAC5 role
 * Symbol: func_1151B0
 * Name: UpdateBoostActor
 * Kind: inferred
 * Subsystem: Skyboard / Boost
 * Confidence: medium
 * Behavior: Advances three wrapped animation phases and blends the actor
 *   colour between two fixed colours with a sine of the first phase. It
 *   combines the actor matrix with a fixed offset matrix without changing the
 *   position, and while the state is active it runs the emitter timer, starts
 *   periodic effects and clears the active flag. When an object lies within
 *   five units it plays a sound, refreshes the trail and switches the actor to
 *   mode 2 unless the game mode is 5.
 * Evidence: fmodf wraps the phases and sinf drives the blend; func_0FD6F8
 *   multiplies two matrices and the position is saved and restored around it.
 *   func_018848 collects nearby objects, func_0733A8 starts a sound and
 *   func_113BC0 changes the actor mode. The names of the effects behind
 *   func_144CC8, func_147198 and func_0E8160 are not proven.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x116410
 */

/* LEVEL_22.REL:0x116410 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Matrix {
    float m[3][4];
    Vec3 pos;
    float w;
} Matrix;

typedef struct Sound {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct EffectTable {
    char pad000[0x364];
    Matrix offset;
    Sound *pickup;
    char pad3A8[8];
    int trail;
    char pad3B4[4];
    int boost;
} EffectTable;

typedef struct EffectArgs {
    int owner;
    char pad04[4];
    char *data;
} EffectArgs;

typedef struct Tuning {
    char pad00[0x10];
    float frames;
} Tuning;

typedef struct Game {
    char pad000[0x108];
    unsigned short mode;
} Game;

typedef struct State {
    char pad000[0x5C];
    int owner;
    char pad060[0x6C];
    char trail[0x30];
    float phase0;
    float phase1;
    float phase2;
    float timer;
    unsigned char active;
    unsigned char stop;
    char pad10E[0xA];
    float level;
} State;

typedef struct Actor {
    Matrix m;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[0xC];
    unsigned int colour;
} Actor;

extern float fmodf(float a, float b);
extern float sinf(float x);
extern void func_0FD6F8(void *out, void *left, void *right);
extern void func_113FF8(Actor *o);
extern void func_113A88(Actor *o);
extern void func_113BC0(Actor *o, int from, int to);
extern void func_144CC8(int effect, EffectArgs *args, int frames);
extern void func_0E8160(int effect, Vec3 *pos, char *data);
extern void func_147198(int effect, State *s, int count);
extern int func_018848(float radius, void *out, int max, Vec3 *pos, int a, int b, int c, int d);
extern void func_0733A8(Actor *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float a, float b, float c, float d);
extern Vec3 D_001752D8;
extern Tuning D_001663F0;
extern unsigned char D_00166438;
extern unsigned char D_0016645A;
extern unsigned char D_0016645B;
extern int D_00166460;
extern unsigned int D_00153338;
extern EffectTable D_002E7480;
extern EffectArgs D_002E7840;
extern int D_002E7828;
extern int D_002E7830;
extern char D_002E7430[];
extern Game D_00186D40;

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline unsigned int PackColour(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

void func_1151B0(Actor *o)
{
    State *s = o->state;
    Vec3 save;
    void *found[4];
    float r;
    float inv;

    s->phase0 = fmodf(s->phase0 + 1.0f, 16.6749992f);
    s->phase1 = fmodf(s->phase0 + 1.0f, 54.0000038f);
    s->phase2 = fmodf(s->phase0 + 1.0f, 54.0000038f);
    r = sinf(s->phase0 * 6.2831855f / 16.6749992f) * 0.5f + 0.5f;
    inv = 1.0f - r;
    o->colour = PackColour((int)(inv * 255.0f + r * 255.0f),
                           (int)(inv * 128.0f + r * 64.0f),
                           (int)(inv * 128.0f + r * 64.0f),
                           (int)(inv * 128.0f + r * 255.0f));
    Copy(&save, &o->m.pos);
    Copy(&o->m.pos, &D_001752D8);
    func_0FD6F8(o, o, &D_002E7480.offset);
    Copy(&o->m.pos, &save);
    if (s->active) {
        if (D_00166438)
            func_113FF8(o);
        s->timer += 60.0f * (1.0f / 25);
        while (!s->stop && 0.0f < s->timer) {
            int n;

            n = (int)(60.0f * (1.0f / 25) * D_001663F0.frames);
            D_002E7840.owner = s->owner;
            D_002E7840.data = s->trail;
            func_144CC8(D_002E7480.boost, &D_002E7840, n);
            s->timer -= (float)n;
        }
        if (D_0016645A && s->level < 256.0f && (float)(D_00153338 % 120) < (18.0f / STEP))
            func_0E8160(D_002E7828, &o->m.pos, D_002E7430);
        if (D_0016645B && s->level < 256.0f && D_00153338 % 120 == 0)
            func_147198(D_002E7830, s, D_00166460);
        s->active = 0;
    }
    func_113A88(o);
    if (func_018848(5.0f, found, 2, &o->m.pos, 0x469, 0x41, 10, 1) > 0) {
        Sound *sound = D_002E7480.pickup;
        Game *game = &D_00186D40;

        if (sound != 0)
            func_0733A8(o, sound, 0, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
        func_147198(D_002E7480.trail, s, 8);
        if (game->mode != 5)
            func_113BC0(o, o->mode, 2);
    }
}

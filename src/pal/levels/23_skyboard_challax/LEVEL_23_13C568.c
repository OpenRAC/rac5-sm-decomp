/* RAC5 role
 * Symbol: func_13C568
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
 * Evidence: fmodf wraps the phases and sinf drives the blend; func_115DD8
 *   multiplies two matrices and the position is saved and restored around it.
 *   func_01AEF8 collects nearby objects, func_077DD0 starts a sound and
 *   func_13AF78 changes the actor mode. The names of the effects behind
 *   func_1B7F40, func_1BB220 and func_0FCD00 are not proven.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x13D7F0
 */

/* LEVEL_23.REL:0x13D7F0 */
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
extern void func_115DD8(void *out, void *left, void *right);
extern void func_13B3B0(Actor *o);
extern void func_13AE40(Actor *o);
extern void func_13AF78(Actor *o, int from, int to);
extern void func_1B7F40(int effect, EffectArgs *args, int frames);
extern void func_0FCD00(int effect, Vec3 *pos, char *data);
extern void func_1BB220(int effect, State *s, int count);
extern int func_01AEF8(float radius, void *out, int max, Vec3 *pos, int a, int b, int c, int d);
extern void func_077DD0(Actor *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float a, float b, float c, float d);
extern Vec3 D_001EAFD8;
extern Tuning D_001DA8E8;
extern unsigned char D_001DA930;
extern unsigned char D_001DA952;
extern unsigned char D_001DA953;
extern int D_001DA958;
extern unsigned int D_001C73B8;
extern EffectTable D_00363098;
extern EffectArgs D_00363458;
extern int D_00363440;
extern int D_00363448;
extern char D_00363048[];
extern Game D_002025C0;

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

void func_13C568(Actor *o)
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
    Copy(&o->m.pos, &D_001EAFD8);
    func_115DD8(o, o, &D_00363098.offset);
    Copy(&o->m.pos, &save);
    if (s->active) {
        if (D_001DA930)
            func_13B3B0(o);
        s->timer += 60.0f * (1.0f / 25);
        while (!s->stop && 0.0f < s->timer) {
            int n;

            n = (int)(60.0f * (1.0f / 25) * D_001DA8E8.frames);
            D_00363458.owner = s->owner;
            D_00363458.data = s->trail;
            func_1B7F40(D_00363098.boost, &D_00363458, n);
            s->timer -= (float)n;
        }
        if (D_001DA952 && s->level < 256.0f && (float)(D_001C73B8 % 120) < (18.0f / STEP))
            func_0FCD00(D_00363440, &o->m.pos, D_00363048);
        if (D_001DA953 && s->level < 256.0f && D_001C73B8 % 120 == 0)
            func_1BB220(D_00363448, s, D_001DA958);
        s->active = 0;
    }
    func_13AE40(o);
    if (func_01AEF8(5.0f, found, 2, &o->m.pos, 0x469, 0x41, 10, 1) > 0) {
        Sound *sound = D_00363098.pickup;
        Game *game = &D_002025C0;

        if (sound != 0)
            func_077DD0(o, sound, 0, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
        func_1BB220(D_00363098.trail, s, 8);
        if (game->mode != 5)
            func_13AF78(o, o->mode, 2);
    }
}

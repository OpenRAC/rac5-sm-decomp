/* RAC5 role
 * Symbol: func_1D4E00
 * Name: FinishSeatSequence
 * Kind: descriptive
 * Subsystem: Player / Scripted sequence
 * Confidence: medium
 * Behavior: Ends a scripted sequence held by its argument. In step 2 it only
 *   enables the entry stored in D_0023CB4C and clears the step. Otherwise it
 *   hides the actor part, moves the player record D_002843D0 to the exit point
 *   of the start matrix, drops it on the ground in step 1, releases the
 *   attached sound, turns the player away from the part and resets four camera
 *   channels. The frame time that it receives is not read.
 * Evidence: The exit point is written to the player position through
 *   func_137108, the ground distance comes from func_021150, and func_0039A0,
 *   func_0039C8, func_0039F8 and func_003A20 get the same arguments. The
 *   original meaning of the step values and of the flag bit cleared in the
 *   player record is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1D4E00; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1D4E00 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    int m[16];
} Matrix;

typedef struct Part {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x2C];
    int color;
    char pad70[6];
    unsigned char group;
    unsigned char visible;
} Part;

typedef struct Actor {
    char pad00[0x10];
    Part *part;
    char pad14[0x78];
    float exit[4];
} Actor;

typedef struct Sound {
    char pad00[0x64];
    unsigned flags;
} Sound;

typedef struct State {
    char pad00[0x2B];
    unsigned char visible;
    char pad2C[0x20];
    unsigned char group;
    char pad4D[0x6B];
    Matrix start;
    char padF8[0x0C];
    Sound *sound;
} State;

typedef struct Player {
    char pad000[0x30];
    Vec3 pos;
    char pad03C[0xC4];
    short mode;
    short timer;
    char pad104[0x498];
    void *model;
    char pad5A0[0x3C0];
    long flags;
} Player;

typedef struct Sequence {
    char pad00[0x45];
    unsigned char step;
    unsigned char running;
    char pad47[0x0D];
    Actor *actor;
    State *state;
} Sequence;

typedef struct Hit {
    Vec3 normal;
    short surface;
    short flags;
    void *object;
    int kind;
} Hit;

extern int D_0023CB4C;
extern Player D_002843D0;
extern float D_0027E984;

extern float sqrtf(float x);
extern void SND_StartSoundThread(void) __asm__("SND_StartSoundThread__Fv");
extern int func_01B220(int entry, int enabled);
extern void func_137108(float *out, float *m, float *src);
extern void func_040340(void *value);
extern void func_084AC8(void *o, float t, unsigned idx);
extern void func_0242E0(void *o, int state);
extern void func_024460(void *r, int mode);
extern int func_021150(float height, float *drop, Hit *hit, Vec3 *pos, int kind, int group, void *skip);
extern void func_1D3538(int on);
extern void func_0411D0(void *object, unsigned int enabled);
extern void func_0845F8(Sound *o, int notify);
extern void func_084758(Sound *o);
extern void func_001138(int index);
extern void func_08FE38(unsigned int value);
extern void func_0038E8(Vec4 *v, int time, int kind, float scale);
extern void func_040368(void *o, Vec4 *v);
extern void func_0039A0(int a, float value, int b);
extern void func_0039C8(int a, float value, int b);
extern void func_0039F8(int a, float value, int b);
extern void func_003A20(int a, float value, int b);
extern void func_02A628(void);

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float LengthSq(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Normalize(Vec4 *v)
{
    float d = LengthSq(v);

    if (!(d < 2.384185791015625e-7f)) {
        float len = Sqrt(d);
        Scale(v, 1.0f / len);
    }
}

static inline void Negate(Vec4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void StopSound(Sound *s)
{
    func_0845F8(s, 1);
    if (s->flags & 6)
        func_084758(s);
}

void func_1D4E00(Sequence *q, float step)
{
    Actor *actor = q->actor;
    State *state = q->state;
    Player *player;
    Vec3 *pos;

    if (q->step == 2) {
        if (D_0023CB4C != -1)
            func_01B220(D_0023CB4C, 1);
        q->step = 0;
        return;
    }
    actor->part->color = 0xFF000000;
    player = &D_002843D0;
    pos = &player->pos;
    *(Matrix *)actor->part = state->start;
    func_137108((float *)pos, (float *)actor->part, actor->exit);
    func_040340(pos);
    func_084AC8(player->model, 0.0f, 0);
    func_0242E0(player, 1);
    func_024460(player, 1);
    player->flags &= ~(1L << 60);
    if (q->step != 0) {
        if (q->step == 1) {
            Hit hit;
            float drop = 0.0f;
            unsigned char found = func_021150(pos->y - D_0027E984, &drop, &hit, pos, 8, 0, player->model);

            if (found) {
                player->pos.y -= drop;
                func_040340(pos);
            }
            SND_StartSoundThread();
            q->step = 0;
        }
    }
    func_1D3538(1);
    actor->part->visible = state->visible;
    actor->part->group = state->group;
    func_0411D0(player, 1);
    player->timer = 0;
    player->mode = 2;
    StopSound(state->sound);
    state->sound = 0;
    func_001138(0);
    func_08FE38(2);
    {
        Vec4 dir;

        Sub(&dir, &actor->part->pos, (Vec4 *)&player->pos);
        Normalize(&dir);
        func_0038E8(&dir, 1000, 3, 1.0f);
        Negate(&dir);
        func_040368(player, &dir);
    }
    func_0039A0(0, 1.0f, 2);
    func_0039C8(0, 1.0f, 2);
    func_0039F8(0, 1.0f, 2);
    func_003A20(0, 1.0f, 2);
    func_02A628();
    q->running = 0;
}

/* RAC5 role
 * Symbol: func_181B50
 * Name: MovePlatformStep
 * Kind: descriptive
 * Subsystem: Platforms / Motion
 * Confidence: high
 * Behavior: Advances the progress of a platform by 1/75. Past 1 it stops the
 *   sound, stores the end state chosen by the direction and returns 1.
 *   Otherwise it eases the height between 3 and 13, tells the player the
 *   height change when he stands on the platform, files its collision proxy
 *   again, starts the sound if none is playing and returns 0.
 * Evidence: D_0021C8C0 is the player record: its ground pointer is compared
 *   with the platform before the lift is stored. func_07D450 and func_07D5B8
 *   start and stop the positional sound, and func_091CC8 files the proxy. The
 *   meaning of player state 24 is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x182FB0
 */

/* LEVEL_09.REL:0x182FB0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Platform Platform;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Platform *owner;
    struct Proxy **link;
} Proxy;

typedef struct State {
    Proxy proxy;
    char *sound;
} State;

struct Platform {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char part;
    char pad45;
    unsigned char mode;
    char pad47[0x11];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float progress;
};

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float min;
    float max;
    float pitch;
} Sound;

typedef struct Player {
    char pad000[0x100];
    short state;
    char pad102[0x32];
    int counter;
    char pad138[0x30];
    int reason;
    char pad16C[0x1C8];
    Platform *ground;
    char pad338[0x628];
    unsigned long flags;
    char pad968[0x140];
    float lift;
} Player;

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern Player D_0021C8C0;
extern Sound *D_001F2524;
extern Grid D_00216E78[];

extern void func_07D450(Platform *o, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume, float min, float max, float pitch);
extern void func_07D5B8(char *sound);
extern int func_07E810(Vec4 *low, Vec4 *high, Platform *o);
extern void func_091CC8(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline float Ease(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

static inline void PlaySound(Platform *o, Sound *sound, char **handle)
{
    if (sound != 0)
        func_07D450(o, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->min, sound->max, sound->pitch);
}

static inline void StopSound(char **handle)
{
    if (*handle != 0) {
        func_07D5B8(*handle);
        *handle = 0;
    }
}

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_091CC8(&D_00216E78[grid], p, low, high, flags);
}

static inline unsigned int ProxyFlags(Platform *o)
{
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    bits = (o->flags & 0x1420) | 1;
    if (part->w0C != 0)
        bits |= 0x80;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07E810(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static inline void CarryPlayer(Platform *o, float before)
{
    Player *player = &D_0021C8C0;

    if (player->ground == o) {
        player->lift = o->pos.y - before;
        player->flags |= 0x80000000000000;
        if (player->state == 24) {
            player->state = 4;
            player->reason = 2;
            player->counter = 0;
        }
    }
}

int func_181B50(Platform *o, int up)
{
    State *state = o->state;
    float before;

    o->progress += (0.013333334f * STEP);
    if (o->progress > 1.0f) {
        StopSound(&state->sound);
        if (up)
            o->mode = 1;
        else
            o->mode = 0;
        return 1;
    }
    before = o->pos.y;
    if (up) {
        float from = 3.0f;
        float to = 13.0f;

        o->pos.y = Ease(&from, &to, o->progress);
    } else {
        float from = 13.0f;
        float to = 3.0f;

        o->pos.y = Ease(&from, &to, o->progress);
    }
    CarryPlayer(o, before);
    UpdateProxy(&state->proxy, ProxyFlags(o));
    if (state->sound == 0)
        PlaySound(o, D_001F2524, &state->sound);
    return 0;
}

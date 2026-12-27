/* RAC5 role
 * Symbol: func_183F88
 * Name: UpdateLvl09Televator
 * Kind: descriptive
 * Subsystem: Level 09 / Televator
 * Confidence: high
 * Behavior: Per-frame update of the televator of level 9. It waits until its
 *   screen object is ready, starts the stage movie if it was not seen yet,
 *   then lifts the platform and the player by a fixed step while a sound
 *   plays. After two seconds the display fades, and platform and player are
 *   moved to the arrival point with the same offset between them. The platform
 *   then eases to its final height within one second under a fixed camera, the
 *   camera is released and the televator is marked as arrived. The screen
 *   object follows 0.02 above the platform every frame.
 * Evidence: The class table of Lvl09Televator holds this address as its
 *   update entry, next to the accepted start function LEVEL_09:0x183D70 which
 *   snaps the platform to the same arrival point D_0020CAC8 when the arrived
 *   byte is set. func_184810 is the movie callback that sets state 2,
 *   D_0021C8C0 is the player record, and func_091CC8 with func_07E810 are the
 *   accepted proxy registration calls.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1853E8
 */

/* LEVEL_09.REL:0x1853E8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x28];
    void (*refresh)(Actor *actor);
} Functions;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    Functions *functions;
    char pad14[0x2B];
    unsigned char mode;
} Model;

typedef struct {
    Actor *screen;
} Link;

typedef struct Voice Voice;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
    Voice *voice;
    unsigned char arrived;
} Proxy;

struct Actor {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    char pad46[0xE];
    Link *link;
    Proxy *proxy;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    Matrix matrix;
    char pad040[0x29C];
    float ground;
    float last_ground;
    char pad2E4[0x58];
    float floor;
    char pad340[0x620];
    unsigned long state_bits;
    char pad968[0x140];
    float lift;
} Player;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

#define FRAMES(count) ((count) * 0.016666668f)

typedef void (*MovieCallback)(Actor *actor);

extern Sound *D_001F255C;
extern int D_002043F0;
extern const Vec3 D_0020CAC8;
extern Pool D_00216E78[];
extern Player D_0021C8C0;

extern void func_003170(Vec3 *position, int snap, float rate);
extern void func_003380(Vec3 *direction);
extern void func_0036E8(int priority, float distance, float rate, int mode);
extern void func_003718(int priority, float height, float rate, int mode);
extern void func_003748(int priority, float angle, float rate, int mode);
extern void func_003838(float angle, int priority, float rate, int mode);
extern void func_003888(int priority, float angle, float rate, int mode);
extern void func_003970(int priority, float rate, int mode);
extern void func_003998(int priority, float rate, int mode);
extern void func_0039C8(int priority, float rate, int mode);
extern void func_0039F0(int priority, float rate, int mode);
extern void func_017720(int id, int value);
extern Vec3 *func_019740(void);
extern void func_025A18(int movie, int subtitles, MovieCallback done, MovieCallback skipped, Actor *actor, int next, int fade);
extern int func_026530(int offset, int index);
extern int func_026DF0(int stage, unsigned int key, int value);
extern void func_0382B8(int value);
extern void func_07D450(Actor *actor, Sound *sound, Voice **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_07D5B8(Voice *voice);
extern int func_07E810(Vec4 *min, Vec4 *max, Actor *actor);
extern void func_0847A0(int value);
extern void func_091CC8(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_0A32B0(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A32E8(int index);
extern void func_14FC70(Actor *actor, Vec3 *position);
extern void func_184810(Actor *actor);

static __inline__ int IsReady(Actor *actor)
{
    return actor->state == 1;
}

static __inline__ int StageMark(int stage, int index)
{
    return func_026530((stage - 1) * 2 + 4, index);
}

static __inline__ unsigned int ProxyFlags(Actor *actor)
{
    Model *model = actor->model;
    ModelEntry *entry = &model->entries[actor->model_index];
    unsigned int flags = (actor->flags & 0x1420) | 1;

    if (entry->option0C != 0)
        flags |= 0x80;
    if (entry->option10 != 0)
        flags |= 0x100;
    if (entry->option14 != 0)
        flags |= 0x200;
    if (model->mode == 1)
        flags |= 0x800;
    if (((unsigned int)actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_091CC8(&D_00216E78[far], proxy, min, max, flags);
}

static __inline__ void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_07E810(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Play(Actor *actor, Sound *sound, Voice **voice)
{
    if (sound)
        func_07D450(actor, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ float RideHeight(float t, const float *from)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return 0.72f;
    return (0.72f - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ void FlatOffset(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Refresh(Actor *actor)
{
    if (actor->model->functions->refresh)
        actor->model->functions->refresh(actor);
}

void func_183F88(Actor *actor)
{
    Link *link = actor->link;
    Proxy *proxy = actor->proxy;
    Player *player;
    Vec3 *place;

    if (actor->state == 0) {
        if (IsReady(link->screen)) {
            func_0847A0(0);
            actor->timer = 0.0f;
            actor->state = 1;
        }
    } else if (actor->state == 1) {
        func_026DF0(D_002043F0, 0xED3DE606, 1);
        if (StageMark(D_002043F0, 1) == 0) {
            func_025A18(1, 1, func_184810, 0, actor, -1, 1);
            actor->flags |= 0x10;
        } else {
            actor->timer = 0.0f;
            actor->state = 2;
            actor->flags &= ~0x10;
        }
    } else if (actor->state == 2) {
        if (proxy->voice == 0)
            Play(actor, D_001F255C, &proxy->voice);
        func_017720(0x13, 1);
        player = &D_0021C8C0;
        place = (Vec3 *)&player->matrix.position;
        actor->matrix.position.y += (0.16666667f * STEP);
        player->lift = (0.16666667f * STEP);
        player->state_bits |= 0x80000000000000UL;
        MoveProxy(proxy, ProxyFlags(actor));
        actor->timer += (1.0f / 25.0f);
        if (actor->timer >= 2.0f) {
            func_0A32B0(0, 0xFF000000, 0x26, 0x26, 0x1F, 0);
            if (func_0A32E8(0)) {
                Vec3 *position = func_019740();
                const Vec3 *arrival = (Vec3 *)&actor->matrix.position;
                Vec2 offset;
                float z;

                FlatOffset(&offset, position, arrival);
                Copy((Vec3 *)&actor->matrix.position, &D_0020CAC8);
                place->y = actor->matrix.position.y;
                place->x = arrival->x + offset.x;
                z = arrival->z + offset.y;
                player->last_ground = player->ground = place->y;
                place->z = z;
                player->floor = actor->matrix.position.y;
                func_003970(0, FRAMES(18.0f), 3);
                func_003998(0, FRAMES(18.0f), 3);
                func_0039C8(0, FRAMES(18.0f), 3);
                func_0039F0(0, FRAMES(18.0f), 3);
                func_003170((Vec3 *)&player->matrix.position, 1, 0.0f);
                func_003380((Vec3 *)&player->matrix.forward);
                actor->timer = 0.0f;
                actor->state = 3;
            }
        }
    } else if (actor->state == 3) {
        float old;

        player = &D_0021C8C0;
        player->state_bits |= 0x80000000000000UL;
        old = actor->matrix.position.y;
        actor->matrix.position.y = RideHeight(actor->timer, &D_0020CAC8.y);
        player->lift += actor->matrix.position.y - old;
        MoveProxy(proxy, ProxyFlags(actor));
        actor->timer += (1.0f / 50.0f);
        if (actor->timer >= 1.0f) {
            if (proxy->voice)
                func_07D5B8(proxy->voice);
            func_003970(0, 0.12f, 0);
            func_003998(0, 0.12f, 0);
            func_0039C8(0, 0.12f, 0);
            func_0039F0(0, 0.12f, 0);
            func_003170((Vec3 *)&player->matrix.position, 1, 0.0f);
            func_003380((Vec3 *)&player->matrix.forward);
            actor->matrix.position.y = 0.72f;
            player->matrix.position.y = 0.72f;
            actor->state = 4;
            func_0847A0(2);
            proxy->arrived = 1;
        } else {
            Vec3 target;

            Copy(&target, &D_0020CAC8);
            target.y = 0.72f;
            func_0036E8(100, 8.2f, (0.3f * STEP), 0);
            func_003718(100, 3.13f, (0.3f * STEP), 0);
            func_003838(0.0f, 100, (0.3f * STEP), 0);
            func_003888(100, 1.57f, (0.3f * STEP), 0);
            func_003748(100, -0.78f, (0.3f * STEP), 0);
            func_003170(&target, 1, 0.0f);
            func_0382B8(1);
        }
    }
    {
        Vec3 top;

        Copy(&top, (Vec3 *)&actor->matrix.position);
        top.y += 0.02f;
        func_14FC70(link->screen, &top);
    }
    Refresh(link->screen);
}

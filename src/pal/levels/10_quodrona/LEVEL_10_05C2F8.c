/* RAC5 role
 * Symbol: func_05C2F8
 * Name: StartRouteMotion
 * Kind: inferred
 * Subsystem: Hero / Route motion
 * Confidence: medium
 * Behavior: Sets up nine smoothing records and clears the shared state
 *   D_00242378 of a player motion mode, installs func_05BE60 as the update of
 *   the actor skeleton while saving the old one, starts animation 0x14 and an
 *   optional sound. With the second argument set it sets the speed to 150,
 *   picks the first route of the table that fits the current route kind and
 *   puts the player on it.
 * Evidence: func_013428 fills one smoothing record, func_07D358 starts an
 *   animation, func_081000 plays a positional sound and func_060C20 writes a
 *   route point into the player position. func_12CAF8 returns a value from 0
 *   to 5 that is compared with the kind byte of each of eight routes; 5
 *   accepts any route. Which game sequence uses this motion is unknown. The
 *   player always starts at point 0 of the route.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x05C480
 */

/* LEVEL_10.REL:0x05C480 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float value;
    float target;
    int active;
    float rate;
    float damping;
    float limit;
} Smoother;

typedef struct Route Route;
typedef struct Actor Actor;

typedef struct {
    char pad_00[0xE0];
    void (*update)(Actor *actor);
} Skeleton;

struct Actor {
    char pad_00[0x48];
    Skeleton *skeleton;
};

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    Route *routes[8];
    unsigned char kinds[8];
} RouteTable;

typedef struct {
    char pad_00[0x54];
    RouteTable *table;
} Setup;

typedef struct {
    char pad_000[0x10];
    Vec3 direction;
    char pad_01C[0x34];
    Smoother smoothers[9];
    float field_128;
    float field_12C;
    float speed;
    float field_134;
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
    int field_150;
    float field_154;
    unsigned char field_158;
    unsigned char field_159;
    unsigned char field_15A;
    char pad_15B;
    float field_15C;
    float field_160;
    void (*saved_update)(Actor *actor);
    Setup *setup;
    void *sound_object;
    int field_170;
    int field_174;
    int field_178;
    Sound *sound;
    char pad_180[0x18];
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    char pad_1A8[4];
    float field_1AC;
    char pad_1B0[5];
    unsigned char field_1B5;
    unsigned char field_1B6;
    unsigned char field_1B7;
    unsigned char field_1B8;
    unsigned char field_1B9;
    unsigned char field_1BA;
} ModeState;

typedef struct {
    char pad_000[0x34];
    float height;
    char pad_038[0xD0];
    unsigned char field_108;
    char pad_109[0x5F];
    int field_168;
    char pad_16C[0xD0];
    float field_23C;
    float field_240;
    char pad_244[0x98];
    Smoother height_smoother;
    char pad_2F4[0x78];
    int animation;
    char pad_370[0x22C];
    Actor *actor;
} Player;

extern ModeState D_00242378;
extern Vec3 D_00220DF8;
extern float D_001FD948[8];
extern int D_001FD8D0;
extern int D_001FD8D4;

extern void func_013428(Smoother *smoother, float value, float rate, float damping, float limit);
extern void func_05BE60(Actor *actor);
extern void func_060610(Player *player, unsigned char from, unsigned char to);
extern void func_060C20(Player *player, Route *route, int point, int a, int b);
extern void func_061C18(int enabled);
extern void func_07D358(Actor *actor, unsigned int animation, float blend, int mode, int enabled,
                        float time);
extern void func_081000(void *object, Sound *sound, void **handle, int loop, int a, int b, int c,
                        int d, float volume, float pitch, float near, float far);
extern unsigned int func_12CAF8(void);

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void PlaySound(void *object, Sound *sound)
{
    if (sound != 0)
        func_081000(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near,
                    sound->far);
}

void func_05C2F8(Player *player, int move_to_route)
{
    Smoother *smoothers = D_00242378.smoothers;

    func_013428(&smoothers[0], 0.0f, 0.5f, 0.0f, 100000.0f);
    func_013428(&smoothers[1], 0.0f, D_001FD948[4], 0.2f, 100000.0f);
    func_013428(&smoothers[2], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013428(&smoothers[3], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013428(&smoothers[4], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013428(&smoothers[5], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013428(&smoothers[6], 0.0f, 0.3f, 0.2f, 0.12f);
    func_013428(&smoothers[7], 0.0f, 0.3f, 0.2f, (0.075f * STEP));
    func_013428(&smoothers[8], 0.0f, 0.05f, 0.05f, 100000.0f);
    Copy(&D_00242378.direction, &D_00220DF8);
    D_00242378.field_12C = (0.45000002f * STEP);
    D_00242378.field_128 = 1.0f;
    D_00242378.field_134 = 0.0f;
    D_00242378.field_138 = 0.0f;
    D_00242378.field_13C = 0.0f;
    D_00242378.field_144 = 0.0f;
    D_00242378.field_140 = 0.0f;
    D_00242378.field_148 = 0.0f;
    D_00242378.field_14C = 0.0f;
    D_00242378.field_150 = 0;
    D_00242378.field_154 = 0.0f;
    D_00242378.field_158 = 0;
    D_00242378.field_159 = 0;
    D_00242378.field_15A = 0;
    D_00242378.field_15C = 0.0f;
    D_00242378.field_160 = 0.0f;
    if (D_00242378.saved_update == 0)
        D_00242378.saved_update = player->actor->skeleton->update;
    player->actor->skeleton->update = func_05BE60;
    D_001FD8D0 = 0;
    D_001FD8D4 = 0;
    D_00242378.field_170 = 0;
    D_00242378.field_174 = 0;
    D_00242378.field_178 = 0;
    D_00242378.field_198 = 0.0f;
    D_00242378.field_19C = 0.0f;
    D_00242378.field_1A0 = 0.0f;
    D_00242378.field_1A4 = 0.0f;
    D_00242378.field_1AC = 0.0f;
    D_00242378.field_1B5 = 0;
    D_00242378.field_1B6 = 0;
    D_00242378.field_1B7 = 0;
    D_00242378.field_1B8 = 0;
    D_00242378.field_1B9 = 0;
    D_00242378.field_1BA = 0;
    func_013428((Smoother *)&player->field_23C, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013428(&player->height_smoother, player->height, 0.1f, 0.2f, 100000.0f);
    player->field_240 = D_001FD948[0];
    player->field_168 = 1;
    func_060610(player, player->field_108, 2);
    PlaySound(D_00242378.sound_object, D_00242378.sound);
    player->animation = 0x14;
    func_07D358(player->actor, 0x14, 0.2f, 0, 1, 0.0f);
    if (move_to_route) {
        RouteTable *table;
        unsigned int kind;
        int i;

        D_00242378.speed = 125.0f;
        table = D_00242378.setup->table;
        kind = func_12CAF8();
        for (i = 0; i < 8; i++) {
            Route *route = table->routes[i];

            if (route == 0)
                break;
            if (kind == table->kinds[i] || kind == 5) {
                i = 0; /* the first point of the route; retail passes this zero */
                func_060C20(player, route, i, 1, 1);
                break;
            }
        }
    }
    func_061C18(1);
}

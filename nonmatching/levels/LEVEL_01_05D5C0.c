/* RAC5 role
 * Symbol: func_05D5C0
 * Name: StartRouteMotion
 * Kind: inferred
 * Subsystem: Hero / Route motion
 * Confidence: medium
 * Behavior: Sets up nine smoothing records and clears the shared state
 *   D_00238F78 of a player motion mode, installs func_05D128 as the update
 *   of the actor skeleton while saving the old one, starts animation 0x14
 *   and an optional sound. With the second argument set it sets the speed
 *   to 150, picks the first route of the table that fits the current route
 *   kind and puts the player on it.
 * Evidence: func_013680 fills one smoothing record, func_07CD28 starts an
 *   animation, func_0809D0 plays a positional sound and func_061E68 writes
 *   a route point into the player position. func_12EC98 returns a value
 *   from 0 to 5 that is compared with the kind byte of each of eight
 *   routes; 5 accepts any route. Which game sequence uses this motion is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x05D5C0; 15 USA placements
 */

/* USA LEVEL_01.REL:0x05D5C0, 960 bytes, 15 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 960 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes, the source is not accepted: the loop index is
 * increased in the branch that leaves the loop and never read again, and retail holds no
 * instruction of it (blocker 19). With a plain index nine words differ.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x05D5C0 -- resets the motion state and smoothing records of a player mode and moves the player to its start route. */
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

extern ModeState D_00238F78;
extern Vec3 D_00217E78;
extern float D_001F4948[8];
extern int D_001F48D0;
extern int D_001F48D4;

extern void func_013680(Smoother *smoother, float value, float rate, float damping, float limit);
extern void func_05D128(Actor *actor);
extern void func_061858(Player *player, unsigned char from, unsigned char to);
extern void func_061E68(Player *player, Route *route, int point, int a, int b);
extern void func_062E50(int enabled);
extern void func_07CD28(Actor *actor, unsigned int animation, float blend, int mode, int enabled,
                        float time);
extern void func_0809D0(void *object, Sound *sound, void **handle, int loop, int a, int b, int c,
                        int d, float volume, float pitch, float near, float far);
extern unsigned int func_12EC98(void);

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void PlaySound(void *object, Sound *sound)
{
    if (sound != 0)
        func_0809D0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near,
                    sound->far);
}

void func_05D5C0(Player *player, int move_to_route)
{
    Smoother *smoothers = D_00238F78.smoothers;

    func_013680(&smoothers[0], 0.0f, 0.5f, 0.0f, 100000.0f);
    func_013680(&smoothers[1], 0.0f, D_001F4948[4], 0.2f, 100000.0f);
    func_013680(&smoothers[2], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&smoothers[3], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&smoothers[4], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&smoothers[5], 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&smoothers[6], 0.0f, 0.3f, 0.2f, 0.10000001f);
    func_013680(&smoothers[7], 0.0f, 0.3f, 0.2f, 0.075f);
    func_013680(&smoothers[8], 0.0f, 0.05f, 0.05f, 100000.0f);
    Copy(&D_00238F78.direction, &D_00217E78);
    D_00238F78.field_12C = 0.45000002f;
    D_00238F78.field_128 = 1.0f;
    D_00238F78.field_134 = 0.0f;
    D_00238F78.field_138 = 0.0f;
    D_00238F78.field_13C = 0.0f;
    D_00238F78.field_144 = 0.0f;
    D_00238F78.field_140 = 0.0f;
    D_00238F78.field_148 = 0.0f;
    D_00238F78.field_14C = 0.0f;
    D_00238F78.field_150 = 0;
    D_00238F78.field_154 = 0.0f;
    D_00238F78.field_158 = 0;
    D_00238F78.field_159 = 0;
    D_00238F78.field_15A = 0;
    D_00238F78.field_15C = 0.0f;
    D_00238F78.field_160 = 0.0f;
    if (D_00238F78.saved_update == 0)
        D_00238F78.saved_update = player->actor->skeleton->update;
    player->actor->skeleton->update = func_05D128;
    D_001F48D0 = 0;
    D_001F48D4 = 0;
    D_00238F78.field_170 = 0;
    D_00238F78.field_174 = 0;
    D_00238F78.field_178 = 0;
    D_00238F78.field_198 = 0.0f;
    D_00238F78.field_19C = 0.0f;
    D_00238F78.field_1A0 = 0.0f;
    D_00238F78.field_1A4 = 0.0f;
    D_00238F78.field_1AC = 0.0f;
    D_00238F78.field_1B5 = 0;
    D_00238F78.field_1B6 = 0;
    D_00238F78.field_1B7 = 0;
    D_00238F78.field_1B8 = 0;
    D_00238F78.field_1B9 = 0;
    D_00238F78.field_1BA = 0;
    func_013680((Smoother *)&player->field_23C, 0.0f, 0.1f, 0.2f, 100000.0f);
    func_013680(&player->height_smoother, player->height, 0.1f, 0.2f, 100000.0f);
    player->field_240 = D_001F4948[0];
    player->field_168 = 1;
    func_061858(player, player->field_108, 2);
    PlaySound(D_00238F78.sound_object, D_00238F78.sound);
    player->animation = 0x14;
    func_07CD28(player->actor, 0x14, 0.2f, 0, 1, 0.0f);
    if (move_to_route) {
        RouteTable *table;
        unsigned int kind;
        int i;

        D_00238F78.speed = 150.0f;
        table = D_00238F78.setup->table;
        kind = func_12EC98();
        i = 0;
        while (i < 8 && table->routes[i] != 0) {
            if (kind == table->kinds[i] || kind == 5) {
                func_061E68(player, table->routes[i++], 0, 1, 1);
                break;
            }
            i++;
        }
    }
    func_062E50(1);
}

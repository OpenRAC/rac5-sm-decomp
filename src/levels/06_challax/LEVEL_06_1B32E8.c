/* RAC5 role
 * Symbol: func_1B32E8
 * Name: update__WeaponPickup
 * Kind: descriptive
 * Subsystem: WeaponPickup / Update
 * Confidence: high
 * Behavior: Updates a WeaponPickup. Its two glow sprites turn and pulse
 *   above the pickup. Outside state 1 the model turns by a fixed matrix, and
 *   the state becomes 1 when the player already owns the weapon and one check
 *   on it fails. When the player is within reach, the pickup gives its weapon
 *   and shows a message with its name; in state 1 it gives weapons 2 to 15
 *   instead and shows another message. The settings decide whether ammo is
 *   filled up (never for weapon 12 in the second case) and whether the weapon
 *   is selected. A sound is played and the pickup is removed.
 * Evidence: Update callback of the class WeaponPickup at 0x216BC8. The
 *   pickup table has 16 byte rows with the weapon number, a height and a
 *   squared reach. func_023828 changes the owned state of a weapon slot,
 *   func_0235D0 and func_0235F8 test it, func_128B80 returns a text and
 *   func_0B3958 shows a message for 90 frames. That func_0237A0 fills the ammo
 *   is inferred from its use.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1B32E8; one complete USA placement
 */

/* LEVEL_06.REL:0x1B32E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int weapon;
    float height;
    float reach;
    int at_0C;
} PickupInfo;

typedef struct {
    char pad_00;
    unsigned char kind;
    unsigned char equip;
    unsigned char refill;
} PickupSettings;

typedef struct {
    float angle;
    float speed;
    float phase;
    float phase_speed;
    float size;
    float range;
    float at_18;
} Glow;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    PickupSettings *settings;
    Glow *glows;
} Pickup;

typedef struct {
    char pad_000[0x30];
    Vec3 position;
    char pad_03C[0x968];
    int weapon;
} Player;

typedef struct {
    char pad_00[0xB0];
    int texture;
} EffectAssets;

typedef struct {
    char pad_00[0x14];
    float at_14;
    float at_18;
    float at_1C;
    float at_20;
} Sound;

extern PickupInfo D_00216C88[];
extern const float D_00216CD8[];
extern EffectAssets D_00284B40;
extern Player D_00221EC0;
extern char D_00385128[];
extern char D_00385150[];
extern Sound *D_001F7E6C;

extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern char *strcpy(char *d, const char *s);
extern int sprintf(char *text, const char *format, ...);
extern void func_0224E0(void *object, void *text, int weapon, int size);
extern char *func_022D78(unsigned int weapon, int player);
extern int func_0235D0(int weapon, int player);
extern int func_0235F8(int weapon, int player);
extern void func_0237A0(int weapon, int player);
extern int func_023828(unsigned int weapon, int value, int player, int show);
extern int func_025F20(int value);
extern void func_076268(Pickup *pickup, int notify);
extern void func_07A5B0(Pickup *pickup, Sound *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_095928(Vec3 *position, unsigned int flags, float width, float height, int color, float c, float s, int depth);
extern void func_0B37E8(void);
extern void func_0B3958(void *text, void *icon, int time);
extern void func_11BF00(Pickup *out, Pickup *matrix, void *turn);
extern char *func_128B80(int key);
extern unsigned int func_1DA1C0(float x) __attribute__((const));

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float squared = 1.0f - c * c;
    float s = sqrtf(squared);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ float FlatDistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void func_1B32E8(Pickup *pickup)
{
    PickupSettings *settings = pickup->settings;
    PickupInfo *info = &D_00216C88[settings->kind];
    Glow *glows = pickup->glows;
    Vec3 position;
    char name[64];
    int i;
    unsigned int weapon;
    Player *player;

    Copy3(&position, &pickup->position);
    position.y += info->height;
    for (i = 0; i < 2; i++) {
        Glow *glow;
        int color;
        unsigned int flags;
        float size;
        float angle;
        float c;

        glow = &glows[i];
        glow->angle = WrapAngle(glow->angle + glow->speed);
        glow->phase = WrapAngle(glow->phase + glow->phase_speed);
        color = func_1DA1C0(D_00216CD8[i]);
        flags = (D_00284B40.texture << 16) | 0x80007045;
        size = glows[i].size + glows[i].range * sinf(glows[i].phase);
        angle = glows[i].angle;
        c = cosf(angle);
        func_095928(&position, flags, size, size, color, c, SinFromCos(angle, c), -100);
    }
    if (pickup->state != 1) {
        func_11BF00(pickup, pickup, D_00385128);
        if (func_0235D0(info->weapon, -1) != 0 && func_0235F8(info->weapon, -1) == 0)
            func_076268(pickup, 1);
    }
    player = &D_00221EC0;
    if (FlatDistanceSquared(&pickup->position, &player->position) < info->reach) {
        func_022D78(info->weapon, -1);
        if (pickup->state == 1) {
            for (weapon = 2; weapon < 16; weapon++) {
                if (func_0235F8(weapon, -1) != 0) {
                    func_023828(weapon, 1, -1, 0);
                    if (settings->refill != 0 && weapon != 12)
                        func_0237A0(weapon, -1);
                }
            }
            func_025F20(0);
            strcpy(D_00385150, func_128B80(0x26D));
        } else {
            func_023828(info->weapon, 1, -1, 1);
            func_0224E0(player, name, info->weapon, sizeof(name));
            sprintf(D_00385150, func_128B80(0x238), name);
            if (settings->refill != 0)
                func_0237A0(info->weapon, -1);
            if (settings->equip != 0)
                player->weapon = info->weapon;
        }
        func_0B37E8();
        func_0B3958(D_00385150, 0, 90);
        if (D_001F7E6C != 0)
            func_07A5B0(pickup, D_001F7E6C, 0, 0, 0, 0, 0, 1, D_001F7E6C->at_14, D_001F7E6C->at_18, D_001F7E6C->at_1C, D_001F7E6C->at_20);
        func_076268(pickup, 1);
    }
}

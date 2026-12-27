/* RAC5 role
 * Symbol: func_046840
 * Name: LandPlayerOnGround
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Ground check of a player in the falling mode. It probes the
 *   ground and the water under the player, puts him on the water when it is
 *   deep, slides him along a steep surface, or lets him land: height, ground
 *   object, next state, splash effects and a landing time that grows with the
 *   fall speed. Returns 1 when the player landed or entered the water,
 *   otherwise 0.
 * Evidence: func_045A38 returns the ground height, water height, surface
 *   kind and normal; func_0385A0 is called for deep water; func_0EF538 and
 *   func_17AB10 emit effects at the water surface; func_0493F0 starts an
 *   animation. D_001DFC30 is the skill tracker whose count is reset in level
 *   8. The meaning of surface kinds 5 and 6 and of object name 0xB90E7A60 is
 *   not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x046938
 */

/* LEVEL_16.REL:0x046938 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float sqrtf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x24];
    unsigned int name;
} Info;

typedef struct {
    char pad_00[0x40];
    Info *info;
} Object;

typedef struct {
    char pad_000[0x20];
    Vec3 front;
    float front_w;
    Vec3 pos;
    char pad_03C[0xC4];
    short state;
    short next_state;
    char pad_104[0x40];
    float land_time;
    Vec3 normal;
    float slope_limit;
    char pad_158[8];
    int ground_time;
    Object *ground;
    int mode;
    char pad_16C[0x4C];
    float fall_speed;
    char pad_1BC[0x120];
    float height;
    float target_height;
    float height_speed;
    char pad_2E8[0x4C];
    Object *floor;
    char pad_338[0x234];
    float water_height;
    char pad_570[0x3C];
    void *effect;
    char pad_5B0[0x3B0];
    unsigned long flags_low : 32;
    unsigned long in_water : 1;
    unsigned long flags_mid : 7;
    unsigned long wet : 1;
    unsigned long flags_high : 23;
    unsigned long flags_968;
    char pad_970[0x30];
    int gadget;
    char pad_9A4[0x10];
    int gadget_value;
    char pad_9B8[0xE4];
    float slide;
} Player;

typedef struct {
    char pad_00[0x10];
    float volume;
    char pad_14[0xC];
} LevelRow;

typedef struct {
    char pad_00[0xA];
    unsigned char active;
    char pad_0B[3];
    unsigned char step;
} Tutorial;

extern const int D_001D04A0;
extern LevelRow D_001CECD0[];
extern int D_001A2124;
extern char D_001E4040[];
extern char D_001CCD48[];
extern Tutorial D_001DFC30;

extern int func_045A38(Player *player, float *ground, float a, float *water, int *surface, Vec3 *normal, float b);
extern void func_0385A0(Player *player);
extern int func_0493F0(Player *player, int a, int b, int c, float d, float e);
extern void func_125978(void *effect);
extern int func_037BB8(int a, int b, int c, int d, int e, float volume);
extern void func_037E40(Player *player, int value);
extern void func_021540(Player *player, int value);
extern void func_0EF538(int a, Vec4 *pos, Vec3 *dir, char *b);
extern int func_17AB10(Vec4 *pos, char *config, int a, float b, float c, float d, float e);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = 1.0f / Sqrt(square);
    Scale(v, v, k);
}

static inline float Random(float low, float high)
{
    return low + (high - low) * ((float)rand() * 4.656612873077393e-10f);
}

static inline void SetHeight(Player *player, float height)
{
    player->height_speed = 0.0f;
    player->pos.y = height;
    player->target_height = height;
    player->height = height;
}

static inline void RaiseTo(float *value, float low)
{
    if (*value < low)
        *value = low;
}

static inline void StopTutorial(int level)
{
    if (level == 8) {
        if (D_001DFC30.step >= 1 && D_001DFC30.step < 0x40)
            D_001DFC30.active = 0;
    }
}

int func_046840(Player *player)
{
    float ground;
    float water;
    int surface;
    int kind;
    int in_water;
    float old;
    Vec4 pos;
    unsigned int i;

    if (player->mode == 2) {
        ground = 0.0f;
        water = 0.0f;
        in_water = 0;
        kind = func_045A38(player, &ground, 0.0f, &water, &surface, &player->normal, 0.75f);
        if (surface == 2 && player->pos.y < water) {
            if (water - ground > 0.5f) {
                SetHeight(player, water);
                player->fall_speed = 0.0f;
                func_0385A0(player);
                return 1;
            }
            in_water = 1;
        }
        if (player->slide != 0.0f) {
            old = player->pos.y;
            if (old <= ground)
                player->pos.y = ground;
            player->normal.y = 0.0f;
            player->slope_limit = (0.16f * STEP);
            Normalize(&player->normal);
            if (kind == 5)
                return 0;
            if (ground < old)
                return 0;
        }
        if (kind == 5) {
            player->pos.y = ground;
            if (player->state == 4 || player->state == 0xF || player->state == 0x11 || player->state == 0x12) {
                if (player->state == 0xF || player->state == 0x11 || player->state == 0x12) {
                    RaiseTo(&player->fall_speed, -(0.45000002f * STEP));
                    func_0493F0(player, 5, 0, 1, 0.2f, 0.0f);
                    if (player->effect != 0)
                        func_125978(player->effect);
                }
                player->state = 0x36;
                player->slope_limit = (0.16f * STEP);
            }
            player->normal.y = 0.0f;
            Normalize(&player->normal);
        }
        if (kind == 6 && player->pos.y <= ground && player->state != 0x42 && player->next_state != 0x42) {
            func_037BB8(3, 1, 0, 0, 0, D_001CECD0[D_001D04A0 - 16].volume);
            kind = 0;
        }
        if (kind == 0) {
            SetHeight(player, ground);
            func_037E40(player, 1);
            if (player->gadget_value != 0 && player->gadget == 0x10)
                func_021540(player, player->gadget_value);
            if (player->floor != 0 && player->floor->info->name == 0xB90E7A60) {
                if (player->ground != player->floor) {
                    player->ground = player->floor;
                    player->ground_time = 0;
                    StopTutorial(D_001D04A0);
                }
                player->next_state = 0x46;
            } else {
                player->ground_time = 0;
                StopTutorial(D_001D04A0);
                player->next_state = 5;
                if (in_water) {
                    if (water - ground > 0.5f) {
                        func_0385A0(player);
                    } else if (ground < water) {
                        player->wet = 1;
                        player->in_water = 0;
                        player->water_height = water;
                        if ((player->flags_968 & 1) == 0) {
                            pos.x = player->pos.x;
                            pos.y = player->pos.y;
                            pos.z = player->pos.z;
                            pos.y = water;
                            pos.w = 1.0f;
                            func_0EF538(D_001A2124, &pos, &player->front, D_001E4040);
                            for (i = 0; i < 4; i++)
                                func_17AB10(&pos, D_001CCD48, 0, 0.15f, Random((2.0f / 25.0f), (0.083333336f * STEP)), 0.34906587f, 0.43633232f);
                        }
                    }
                }
            }
            if (player->fall_speed <= -(0.6f * STEP))
                player->land_time = 0.23333797f;
            else if (player->fall_speed <= -(0.31200004f * STEP))
                player->land_time = 0.10000199f;
            else
                player->land_time = 0.0f;
            player->fall_speed = 0.0f;
            return 1;
        }
    }
    return 0;
}

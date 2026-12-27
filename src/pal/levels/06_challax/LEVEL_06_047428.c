/* RAC5 role
 * Symbol: func_047428
 * Name: LandFromFall
 * Kind: inferred
 * Subsystem: Hero / Falling and landing
 * Confidence: medium
 * Behavior: Runs while the character is falling. It probes the ground, and
 *   when deep water is above the character it places it on the water surface
 *   and starts the swim state. On a floor contact it places the character on
 *   the floor, picks a recoil value from the fall speed, clears the speed and
 *   starts the landing state, or another state on one special surface class;
 *   in shallow water it also creates splash effects. It returns 1 when the
 *   fall has ended and 0 while it goes on.
 * Evidence: func_046350 is the ground probe that reports the height, the
 *   water level and the kind of ground, func_038C00 sets the state 0x1C and a
 *   flag that hides the shadow, and func_0383B8 is the damage call used for
 *   one kind of ground. func_103DF8 and func_1A6888 create effects around the
 *   position. The names of the ground kinds and of the surface class are not
 *   known.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x047570
 */

/* LEVEL_06.REL:0x047570 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    unsigned int signature;
} MobyClass;

typedef struct {
    char pad_00[0x40];
    MobyClass *mobyClass;
} Moby;

typedef struct {
    char pad_000[0x20];
    Vec3 forward;
    char pad_02C[4];
    Vec3 position;
    char pad_03C[0xC4];
    short state;
    short next_state;
    char pad_104[0x40];
    float recoil;
    Vec3 up;
    float up_rate;
    char pad_158[8];
    int ride_time;
    Moby *ride;
    int air_state;
    char pad_16C[0x4C];
    float fall_speed;
    char pad_1BC[0x120];
    float ground[3];
    char pad_2E8[0x4C];
    Moby *surface;
    char pad_338[0x234];
    float water_height;
    char pad_570[0x3C];
    void *held;
    char pad_5B0[0x3B0];
    long flags;
    long flags2;
    char pad_970[0x30];
    int gadget;
    char pad_9A4[0x10];
    int next_gadget;
    char pad_9B8[0xE4];
    float slide;
} Hero;

typedef struct {
    char pad_00[0xA];
    unsigned char count;
    char pad_0B[3];
    unsigned char step;
} SkillTracker;

typedef struct {
    char pad_00[0x20];
    float values[4][4][4];
} TuningTable;

extern int D_001E34F0;
extern char D_00206D08[];
extern TuningTable D_00208C80;
extern const int D_00209670;
extern SkillTracker D_0021DCB0;
extern char D_00221E70[];

extern float sqrtf(float x);
extern int rand(void);
extern int func_046350(Hero *hero, float *height, float reach, float *water, int *status, Vec3 *normal, float scale);
extern void func_038C00(Hero *hero);
extern void func_0385C8(Hero *hero, int value);
extern void func_022130(Hero *hero, int gadget);
extern int func_04A168(Hero *hero, int index, int first, int second, float blend, float rate);
extern void func_16F1C8(void *held);
extern int func_026840(void);
extern int func_0383B8(float damage, int element, int hit_class, const float *point, const float *direction, void *source);
extern void func_103DF8(int effects, Vec4 *position, Vec3 *direction, char *setup);
extern void *func_1A6888(Vec4 *position, char *setup, int a, float f0, float f1, float f2, float f3);

static __inline__ float GetTuning(int column)
{
    return D_00208C80.values[D_00209670 - 1][func_026840()][column];
}

static __inline__ int TrackerActive(void)
{
    return (unsigned char)(D_0021DCB0.step - 1) < 0x3F;
}

static __inline__ void ResetPresses(void)
{
    if (D_00209670 == 8) {
        if (TrackerActive()) {
            D_0021DCB0.count = 0;
        }
    }
}

static __inline__ void RaiseTo(float *value, float low)
{
    if (*value < low) {
        *value = low;
    }
}

static __inline__ void ResetRide(Hero *hero)
{
    hero->ride_time = 0;
    ResetPresses();
}

static __inline__ void Normalize3(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void SetGround(Hero *hero, float height)
{
    hero->ground[2] = 0.0f;
    hero->position.y = height;
    hero->ground[1] = height;
    hero->ground[0] = height;
}

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Splash(Hero *hero)
{
    Vec4 position;
    unsigned int i;

    position.x = hero->position.x;
    position.z = hero->position.z;
    position.y = hero->water_height;
    position.w = 1.0f;
    func_103DF8(D_001E34F0, &position, &hero->forward, D_00221E70);
    for (i = 0; i < 4; i++) {
        func_1A6888(&position, D_00206D08, 0, 0.15000000596046448f, RandRange((2.0f / 25.0f), (0.0833333358168602f * STEP)), 0.3490658700466156f, 0.4363323152065277f);
    }
}

int func_047428(Hero *hero)
{
    float height;
    float water;
    int status;
    int in_water;
    int kind;

    if (hero->air_state == 2) {
        height = 0.0f;
        water = 0.0f;
        in_water = 0;
        kind = func_046350(hero, &height, 0.0f, &water, &status, &hero->up, 0.75f);
        if (status == 2) {
            if (hero->position.y < water) {
                if (water - height > 0.5f) {
                    SetGround(hero, water);
                    hero->fall_speed = 0.0f;
                    func_038C00(hero);
                    return 1;
                }
                in_water = 1;
            }
        }
        if (hero->slide != 0.0f) {
            float y = hero->position.y;

            if (y <= height) {
                hero->position.y = height;
            }
            hero->up.y = 0.0f;
            hero->up_rate = (0.07999999821186066f * STEP);
            Normalize3(&hero->up);
            if (kind == 5 || height < y) {
                return 0;
            }
        }
        if (kind == 5) {
            hero->position.y = height;
            if (hero->state == 4 || hero->state == 0xF || hero->state == 0x11 || hero->state == 0x12) {
                if (hero->state == 0xF || hero->state == 0x11 || hero->state == 0x12) {
                    RaiseTo(&hero->fall_speed, -(0.2849999964237213f * STEP));
                    func_04A168(hero, 5, 0, 1, 0.20000000298023224f, 0.0f);
                    if (hero->held != 0) {
                        func_16F1C8(hero->held);
                    }
                }
                hero->state = 0x36;
                hero->up_rate = (0.07999999821186066f * STEP);
            }
            hero->up.y = 0.0f;
            Normalize3(&hero->up);
        }
        if (kind == 6 && hero->position.y <= height && hero->state != 0x42 && hero->next_state != 0x42) {
            kind = 0;
            func_0383B8(GetTuning(0), 3, 1, 0, 0, 0);
        }
        if (kind == 0) {
            SetGround(hero, height);
            func_0385C8(hero, 1);
            if (hero->next_gadget != 0 && hero->gadget == 0x10) {
                func_022130(hero, hero->next_gadget);
            }
            if (hero->surface != 0 && hero->surface->mobyClass->signature == 0xB90E7A60) {
                if (hero->ride != hero->surface) {
                    hero->ride = hero->surface;
                    ResetRide(hero);
                }
                hero->next_state = 0x46;
            } else {
                hero->ride_time = 0;
                if (D_00209670 == 8) {
                    if (TrackerActive()) {
                        D_0021DCB0.count = 0;
                    }
                }
                hero->next_state = 5;
                if (in_water) {
                    if (water - height > 0.5f) {
                        func_038C00(hero);
                    } else if (height < water) {
                        hero->flags = (hero->flags | (1L << 40)) & ~(1L << 32);
                        hero->water_height = water;
                        if ((hero->flags2 & 1) == 0) {
                            Splash(hero);
                        }
                    }
                }
            }
            if (hero->fall_speed <= -(0.3799999952316284f * STEP)) {
                hero->recoil = 0.23333797f;
            } else if (hero->fall_speed <= -(0.156000018119812f * STEP)) {
                hero->recoil = 0.1000019907951355f;
            } else {
                hero->recoil = 0.0f;
            }
            hero->fall_speed = 0.0f;
            return 1;
        }
    }
    return 0;
}

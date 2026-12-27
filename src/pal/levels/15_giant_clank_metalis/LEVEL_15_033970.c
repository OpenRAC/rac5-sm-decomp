/* RAC5 role
 * Symbol: func_033970
 * Name: ReactToGround
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Reacts to the ground found under the hero. It asks func_049C28
 *   for the ground height, the water height and the surface kind. By the
 *   returned code it sets the next state 4 or 0x36 with their timers, or eases
 *   the standing height only. Otherwise it stores the ground height as the
 *   target, starts state 0x1F on surface kind 3, and on surface kind 2 enters
 *   the water or draws a splash with four droplets. It then moves the standing
 *   height toward the target with a limited spring, at most two steps a call.
 * Evidence: The spring uses the fields 0x2DC to 0x2F0 of the hero and the
 *   frame time D_001EF29C, and the result is written to the height at 0x34.
 *   func_03C4F8 is called when the water is more than 0.5 above the ground,
 *   and func_10B908 and func_1B2880 receive the point on the water surface.
 *   The names of the states and of the surface kinds are not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x033A20
 */

/* LEVEL_01.REL:0x041AC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad000[0x20];
    Vec4 up;
    Vec4 position;
    char pad040[0xC0];
    short state;
    short nextState;
    char pad104[0x30];
    float stateTime;
    char pad138[0x10];
    char contact[0x0C];
    float speed;
    char pad158[0x10];
    int mode;
    char pad16C[0x4C];
    float fallSpeed;
    char pad1BC[0x120];
    float height;
    float targetHeight;
    float heightSpeed;
    float stiffness;
    float damping;
    float limit;
    char pad2F4[0x278];
    float waterHeight;
    char pad570[0x3F0];
    unsigned long lowFlags : 32;
    unsigned long diving : 1;
    unsigned long midFlags : 7;
    unsigned long wading : 1;
    unsigned long highFlags : 23;
    unsigned long hiddenFlags;
    char pad970[0x12C];
    float landTime;
} Hero;

typedef struct {
    int header[8];
    float values[1][4][4];
} TuningTable;

typedef struct Effect Effect;

extern int D_0016EF70;
extern TuningTable D_0016E580;
extern struct {
    float step;
} D_00143F04;
extern char *D_00149270;
extern char D_0016C608[];
extern char D_0017D270[];

extern int rand(void);
extern int func_022148(void);
extern int func_03BC10(float low, float high, Hero *hero, float *ground, float *water, int *kind, void *contact);
extern void func_02FCB0(Hero *hero);
extern int func_02F610(float range, int a, int b, int c, int d, int e);
extern void func_0D4070(char *effects, Vec4 *point, Vec4 *up, char *settings);
extern Effect *func_0F4EE8(float size, float life, float low, float high, Vec4 *point, char *texture, int flags);
extern void func_0332B8(Hero *hero, int mode);

static __inline__ int IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 1e-05f;
}

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ float GetRange(void)
{
    int level = D_0016EF70;

    if (level != 3)
        return D_0016E580.values[level - 1][func_022148()][0];
    return 1000.0f;
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, float stiffness, float damping, float limit)
{
    int wanted = (int)(D_00143F04.step * 59.998802f);
    int most = 2;
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *vel = (target - *pos) * stiffness - *vel * damping;
            if (*vel > limit) {
                *vel = limit;
            } else if (*vel < -limit) {
                *vel = -limit;
            }
            *pos += *vel;
        } while (--steps != 0);
    }
}

void func_033970(Hero *hero, int notify)
{
    float ground = 0.0f;
    float water = 0.0f;
    int kind;
    int result;
    unsigned char settled;

    result = func_03BC10(0.5f, 0.75f, hero, &ground, &water, &kind, hero->contact);
    if (result == 1) {
        if (kind == 2 && water > hero->position.y) {
            func_02FCB0(hero);
            return;
        }
        hero->nextState = 4;
        hero->mode = 2;
        hero->stateTime = 5.5556664f;
        return;
    }
    if (result == 5) {
        hero->position.y = ground;
        hero->nextState = 0x36;
        hero->fallSpeed = 0.0f;
        hero->speed = (0.08f * STEP);
        hero->mode = 2;
        hero->stateTime = 5.5556664f;
        hero->landTime = 1.000019907951355f;
        return;
    }
    if (result == 6) {
        settled = IsNear(hero->position.y, hero->targetHeight);
        if (!settled)
            return;
        if (hero->state == 0x42)
            return;
        if (hero->nextState == 0x42)
            return;
        if (func_02F610(GetRange(), 3, 1, 0, 0, 0) == 3)
            return;
        hero->targetHeight = ground;
        StepSpring(&hero->height, &hero->heightSpeed, hero->targetHeight, hero->stiffness, hero->damping, hero->limit);
        hero->position.y = hero->height;
        return;
    }
    hero->targetHeight = ground;
    if (kind == 3) {
        hero->nextState = 0x1F;
    } else if (kind == 2) {
        if (water - ground > 0.5f) {
            hero->targetHeight = water;
            func_02FCB0(hero);
        } else if (water > ground) {
            hero->waterHeight = water;
            hero->wading = 1;
            hero->diving = 0;
            if (!(hero->hiddenFlags & 1)) {
                Vec4 point;
                unsigned int i;

                point.x = hero->position.x;
                point.z = hero->position.z;
                point.y = water;
                point.w = 1.0f;
                func_0D4070(D_00149270, &point, &hero->up, D_0017D270);
                for (i = 0; i < 4; i++)
                    func_0F4EE8(0.15f, RandomRange(0.08f, 0.019999996f), 0.34906587f, 0.4363323152065277f, &point, D_0016C608, 0);
            }
            if (notify)
                func_0332B8(hero, 0);
        }
    }
    StepSpring(&hero->height, &hero->heightSpeed, hero->targetHeight, hero->stiffness, hero->damping, hero->limit);
    hero->position.y = hero->height;
}

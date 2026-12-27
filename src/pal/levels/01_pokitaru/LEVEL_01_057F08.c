/* RAC5 role
 * Symbol: func_057F08
 * Name: EnterHeroMovementState
 * Kind: inferred
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Starts the hero animation, the trail and the acceleration of a
 *   new movement state.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x058090
 */

/* LEVEL_01.REL:0x058090 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Animation {
    char pad00[8];
    float speed;
};

struct Moby {
    char pad00[0x48];
    struct Animation *animation;
};

struct Hero {
    char pad000[0x108];
    unsigned short step;
    unsigned short lastStep;
    char pad10C[0x5C];
    int fast;
    char pad16C[0x4C];
    float speed;
    char pad1BC[0x84];
    float groundSpeed;
    char pad244[0x128];
    int animation;
    char pad370[0x22C];
    struct Moby *body;
    char pad5A0[4];
    struct Moby *weapon;
    char pad5A8[0x6F0];
    float velocity[3];
    char padCA4[0x10];
    float turn;
    float swimSpeed;
    float acceleration;
    char padCC0[4];
    int swimState;
    char padCC8[4];
    float depth;
    char padCD0[0x10];
    int stroke;
    char padCE4[0xC];
    void *trail;
    void *bubbles;
};

extern unsigned char D_00238F30;
extern float sqrtf(float x);
extern void func_135EB8(void **trail, struct Moby *body, int flag);
extern void func_135EA0(void);
extern int func_058218(struct Hero *hero);
extern void func_135EB0(struct Moby *body, int kind);
extern int func_04DA70(struct Hero *hero, unsigned int animation, float blend, int c, int d, float start);
extern void func_131468(struct Moby *weapon);
extern void func_07CD28(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_135EC0(void *trail);

static inline void StopTrail(struct Hero *hero)
{
    if (hero->trail != 0) {
        func_135EC0(hero->trail);
        hero->trail = 0;
    }
}

static inline float LengthXZ(float *v)
{
    return sqrtf(v[0] * v[0] + v[2] * v[2]);
}

void func_057F08(struct Hero *hero)
{
    if (hero->step == hero->swimState) {
        return;
    }
    switch (hero->swimState) {
    case 1:
        if (hero->trail == 0 && D_00238F30 == 0) {
            func_135EB8(&hero->trail, hero->body, 0);
        }
        ((void (*)(void **bubbles))func_135EA0)(&hero->bubbles);
        break;
    case 10:
        if (func_058218(hero) != 0) {
            hero->swimState = 2;
            hero->depth = 50.000996f;
        } else {
            hero->swimState = 3;
        }
    case 3:
        func_135EB0(hero->body, 1);
        if (func_04DA70(hero, 69, 0.25f, 0, 1, 0.0f) != 0) {
            hero->body->animation->speed = 0.8f;
        }
        hero->swimSpeed = (0.15999681f * STEP);
        hero->acceleration = (0.0063997447f * (STEP * STEP));
        hero->turn = 0.0f;
        StopTrail(hero);
        break;
    case 2:
    case 4:
        hero->acceleration = (0.0063997447f * (STEP * STEP));
        break;
    case 5:
        if (hero->swimSpeed > 0.0f) {
            hero->fast = 1;
        } else {
            hero->fast = 2;
        }
        hero->acceleration = (0.0063997447f * (STEP * STEP));
        hero->speed = hero->swimSpeed;
        hero->groundSpeed = LengthXZ(hero->velocity);
        func_04DA70(hero, 5, 0.2f, 0, 1, 0.0f);
        break;
    case 6:
        func_131468(hero->weapon);
        if (func_04DA70(hero, 70, 0.25f, 0, 1, 0.4f) != 0) {
            hero->body->animation->speed = 1.5f;
        }
        hero->stroke = 0;
        break;
    case 7:
        func_135EB0(hero->body, 4);
        if (func_04DA70(hero, 19, 0.25f, 0, 1, 0.0f) != 0) {
            hero->body->animation->speed = 1.0f;
        }
        hero->acceleration = (0.0063997447f * (STEP * STEP));
        StopTrail(hero);
        break;
    case 8:
        hero->animation = 61;
        func_07CD28(hero->body, 61, 0.25f, 0, 1, 0.0f);
        hero->body->animation->speed = 1.0f;
        hero->acceleration = (0.0063997447f * (STEP * STEP));
        StopTrail(hero);
        break;
    case 9:
        break;
    }
    hero->step = hero->swimState;
    hero->lastStep = hero->swimState;
}

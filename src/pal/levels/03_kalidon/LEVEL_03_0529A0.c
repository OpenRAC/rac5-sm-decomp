/* RAC5 role
 * Symbol: func_0529A0
 * Name: StartHeroMovementState
 * Kind: inferred
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Starts the hero animation of a new movement state, plays its
 *   sound and sets a drag vector or removes the velocity along the up
 *   direction.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x052B28
 */

/* LEVEL_03.REL:0x052B28 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Animation {
    char pad00[8];
    float speed;
};

struct Moby {
    char pad00[0x48];
    struct Animation *animation;
};

struct Hero {
    char pad000[0x10];
    struct Vec up;
    char pad01C[0xEC];
    unsigned short step;
    unsigned short lastStep;
    char pad10C[0x5C];
    int fast;
    char pad16C[0x48];
    struct Vec velocity;
    char pad1C0[0x134];
    struct Vec gravity;
    char pad300[0x29C];
    struct Moby *body;
    char pad5A0[4];
    struct Moby *weapon;
    char pad5A8[0x6B4];
    struct Vec4 drag;
    int glideState;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

extern struct Sound *D_0020CC80;
extern struct {
    struct Sound *sound;
} D_0020CC88;
extern struct Vec4 D_00230D78;
extern void func_12F830(struct Moby *weapon);
extern int func_04BCD0(struct Hero *hero, unsigned int animation, float blend, int c, int d, float start);
extern void func_07C938(struct Moby *moby, float start, unsigned int animation);
extern void func_0807B0(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern void func_03A0C0(struct Hero *hero);
extern void func_003498(struct Vec4 *camera);
extern void func_067740(struct Hero *hero, struct Vec4 *camera);

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_0807B0(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void Copy(struct Vec4 *to, struct Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static inline void Scale(struct Vec *out, struct Vec *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static inline float Dot(struct Vec *a, struct Vec *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void RemoveAlong(struct Vec *v, struct Vec *axis)
{
    float along = Dot(v, axis);

    v->x -= axis->x * along;
    v->y -= axis->y * along;
    v->z -= axis->z * along;
}

void func_0529A0(struct Hero *hero)
{
    struct Vec4 camera[3];

    if (hero->step == hero->glideState) {
        return;
    }
    switch (hero->glideState) {
    case 1:
        func_04BCD0(hero, 41, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        func_12F830(hero->weapon);
        if (func_04BCD0(hero, 12, 0.1f, 0, 1, 0.4f) != 0) {
            hero->body->animation->speed = 1.6f;
        }
        if (hero->weapon != 0) {
            func_07C938(hero->weapon, 0.0f, 3);
            hero->weapon->animation->speed = 1.6f;
        }
        break;
    case 6:
        func_04BCD0(hero, 26, 0.05f, 0, 1, 0.0f);
        break;
    case 2:
        PlaySound(hero->body, D_0020CC80);
        hero->fast = 1;
        Scale((struct Vec *)&hero->drag, &hero->gravity, 0.08399999f);
        func_04BCD0(hero, 4, 0.2f, 0, 1, 0.0f);
        break;
    case 3:
        func_04BCD0(hero, 5, 0.2f, 0, 1, 0.0f);
        break;
    case 4:
        Copy(&hero->drag, &D_00230D78);
        hero->fast = 0;
        PlaySound(hero->body, D_0020CC88.sound);
        func_04BCD0(hero, 6, 0.1f, 0, 1, 0.0f);
        break;
    case 7:
        func_04BCD0(hero, 18, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        hero->fast = 1;
        Scale((struct Vec *)&hero->drag, &hero->gravity, (0.04f * STEP));
        func_04BCD0(hero, 19, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        func_03A0C0(hero);
        func_003498(camera);
        func_067740(hero, camera);
        break;
    case 10:
        func_04BCD0(hero, 92, 0.05f, 0, 1, 0.0f);
        RemoveAlong(&hero->velocity, &hero->up);
        break;
    case 0:
        break;
    }
    hero->step = hero->glideState;
    hero->lastStep = hero->glideState;
}
